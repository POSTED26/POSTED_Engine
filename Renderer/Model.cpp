#include "Model.h"

#include <map>
#include <filesystem>

#include "../engine/Log.h"

#include "../external/RapidObj/rapidobj.hpp"


struct VertexData
{
	int pos;
	int tex;
	int normal;

	bool operator<(const VertexData& other) const
	{
		if (pos != other.pos)
			return pos < other.pos;

		if (tex != other.tex)
			return tex < other.tex;

		return normal < other.normal;
	}
	//VertexData(int pos, int tex, int normal) : pos(pos), tex(tex), normal(normal) {};
};

struct MeshBuilder
{
    std::vector<unsigned int> idx;
    std::vector<float> vertexArray;
    std::map<VertexData, int> vertices;
    int key = 0;
};



bool Model::LoadObjFile(const char* modelPath)
{
    std::filesystem::path filePath = modelPath;
    rapidobj::Result result = rapidobj::ParseFile(filePath);

    if (result.error)
    {
        Log::Error("Error loading OBJ: " + result.error.code.message() +
            " (Line " + std::to_string(result.error.line_num) + "): " +
            result.error.line);
        return false;
    }


    if (!rapidobj::Triangulate(result))
    {
        Log::Error("Error Triangulate OBJ: " + result.error.code.message());
        return false;
    }

    // 1. Load materials into your Material class using your Vec3
    materials.clear();
    for (const auto& mat : result.materials)
    {
        Material m;
        Vec3 ambient(mat.ambient[0], mat.ambient[1], mat.ambient[2]);
        Vec3 diffuse(mat.diffuse[0], mat.diffuse[1], mat.diffuse[2]);
        Vec3 specular(mat.specular[0], mat.specular[1], mat.specular[2]);
        float shininess = mat.shininess > 0.0f ? mat.shininess : 1.0f;


        std::filesystem::path baseDir = filePath.parent_path();
        if (!mat.diffuse_texname.empty())
        {
            std::filesystem::path texPath = baseDir / mat.diffuse_texname;
            m.LoadDiffuseTexture(texPath.string());
        }

        // normal map
        if (!mat.bump_texname.empty())
        {
            std::filesystem::path norPath = baseDir / mat.bump_texname;
            m.LoadNormalTexture(norPath.string());
        }

        m.Initialize(ambient, diffuse, specular, shininess);
        materials.push_back(m);
    }

    // Fallback material if the OBJ has faces without a material
    Material defaultMat;
    defaultMat.Initialize(Vec3(0.1f, 0.1f, 0.1f), Vec3(0.8f, 0.8f, 0.8f), Vec3(0.5f, 0.5f, 0.5f), 32.0f);
    materials.push_back(defaultMat);
    int defaultMatIndex = static_cast<int>(materials.size() - 1);

    // 2. Group faces into separate MeshBuilders by material ID
    std::map<int, MeshBuilder> builders;

    for (const auto& shape : result.shapes)
    {
        int numFaces = static_cast<int>(shape.mesh.num_face_vertices.size());

        for (int f = 0; f < numFaces; f++)
        {
            int matId = shape.mesh.material_ids[f];
            if (matId < 0 || matId >= defaultMatIndex)
            {
                matId = defaultMatIndex;
            }

            MeshBuilder& builder = builders[matId];

            for (int v = 0; v < 3; v++)
            {
                const auto& index = shape.mesh.indices[f * 3 + v];
                VertexData vd{ index.position_index, index.texcoord_index, index.normal_index };

                auto [it, inserted] = builder.vertices.try_emplace(vd, builder.key);

                if (!inserted)
                {
                    builder.idx.push_back(it->second);
                }
                else
                {
                    builder.idx.push_back(builder.key);

                    builder.vertexArray.push_back(result.attributes.positions[vd.pos * 3]);
                    builder.vertexArray.push_back(result.attributes.positions[vd.pos * 3 + 1]);
                    builder.vertexArray.push_back(result.attributes.positions[vd.pos * 3 + 2]);

                    if (vd.tex >= 0)
                    {
                        builder.vertexArray.push_back(result.attributes.texcoords[vd.tex * 2]);
                        builder.vertexArray.push_back(result.attributes.texcoords[vd.tex * 2 + 1]);
                    }
                    else
                    {
                        builder.vertexArray.push_back(0.0f);
                        builder.vertexArray.push_back(0.0f);
                    }

                    if (vd.normal >= 0)
                    {
                        builder.vertexArray.push_back(result.attributes.normals[vd.normal * 3]);
                        builder.vertexArray.push_back(result.attributes.normals[vd.normal * 3 + 1]);
                        builder.vertexArray.push_back(result.attributes.normals[vd.normal * 3 + 2]);
                    }
                    else
                    {
                        builder.vertexArray.push_back(0.0f);
                        builder.vertexArray.push_back(0.0f);
                        builder.vertexArray.push_back(0.0f);
                    }

                    // Tangent placeholders (3 floats: indices 8, 9, 10)
                    builder.vertexArray.push_back(0.0f);
                    builder.vertexArray.push_back(0.0f);
                    builder.vertexArray.push_back(0.0f);


                    builder.key++;
                }
            }
        }
    }

    // 3. Initialize one Mesh per material bucket
    meshes.resize(builders.size());
    int meshIdx = 0;

    for (auto& [matId, builder] : builders)
    {
        // Tangent calcs

        const int stride = 11; // pos(3) + tex(2) + normal(3) + tangent(3)

        // 1. Accumulate triangle tangents across shared vertices
        for (size_t i = 0; i < builder.idx.size(); i += 3)
        {
            unsigned int i0 = builder.idx[i + 0];
            unsigned int i1 = builder.idx[i + 1];
            unsigned int i2 = builder.idx[i + 2];

            // Positions
            Vec3 p0(builder.vertexArray[i0 * stride + 0], builder.vertexArray[i0 * stride + 1], builder.vertexArray[i0 * stride + 2]);
            Vec3 p1(builder.vertexArray[i1 * stride + 0], builder.vertexArray[i1 * stride + 1], builder.vertexArray[i1 * stride + 2]);
            Vec3 p2(builder.vertexArray[i2 * stride + 0], builder.vertexArray[i2 * stride + 1], builder.vertexArray[i2 * stride + 2]);

            // UVs
            float u0 = builder.vertexArray[i0 * stride + 3], v0 = builder.vertexArray[i0 * stride + 4];
            float u1 = builder.vertexArray[i1 * stride + 3], v1 = builder.vertexArray[i1 * stride + 4];
            float u2 = builder.vertexArray[i2 * stride + 3], v2 = builder.vertexArray[i2 * stride + 4];

            // Temporary edge and UV delta variables (discarded after this triangle)
            Vec3 edge1 = p1 - p0;
            Vec3 edge2 = p2 - p0;
            float du1 = u1 - u0;
            float dv1 = v1 - v0;
            float du2 = u2 - u0;
            float dv2 = v2 - v0;

            float denom = (du1 * dv2 - du2 * dv1);
            float f = (std::abs(denom) > 1e-6f) ? (1.0f / denom) : 0.0f;

            Vec3 tangent;
            tangent.x = f * (dv2 * edge1.x - dv1 * edge2.x);
            tangent.y = f * (dv2 * edge1.y - dv1 * edge2.y);
            tangent.z = f * (dv2 * edge1.z - dv1 * edge2.z);

            // Accumulate onto all 3 vertices of this triangle
            for (unsigned int vertIdx : { i0, i1, i2 })
            {
                builder.vertexArray[vertIdx * stride + 8] += tangent.x;
                builder.vertexArray[vertIdx * stride + 9] += tangent.y;
                builder.vertexArray[vertIdx * stride + 10] += tangent.z;
            }
        }

        // 2. Normalize every vertex's accumulated tangent
        for (size_t v = 0; v < builder.vertexArray.size(); v += stride)
        {
            Vec3 t(builder.vertexArray[v + 8], builder.vertexArray[v + 9], builder.vertexArray[v + 10]);
            float len = std::sqrt(t.x * t.x + t.y * t.y + t.z * t.z);
            if (len > 1e-6f)
            {
                builder.vertexArray[v + 8] = t.x / len;
                builder.vertexArray[v + 9] = t.y / len;
                builder.vertexArray[v + 10] = t.z / len;
            }
            else
            {
                // Fallback tangent if UVs were missing or degenerate
                builder.vertexArray[v + 8] = 1.0f;
                builder.vertexArray[v + 9] = 0.0f;
                builder.vertexArray[v + 10] = 0.0f;
            }
        }





        VertexLayout layout;
        layout.AddFloat(3); // pos
        layout.AddFloat(2); // tex
        layout.AddFloat(3); // normal
        layout.AddFloat(3); // tangent

        meshes[meshIdx].materialIndex = matId;
        meshes[meshIdx].Initialize(
            builder.vertexArray.data(),
            static_cast<unsigned int>(builder.vertexArray.size() * sizeof(float)),
            builder.idx.data(),
            static_cast<unsigned int>(builder.idx.size() * sizeof(unsigned int)),
            layout
        );
        meshIdx++;
    }

    return true;
}

void Model::Shutdown()
{
    for (int i = 0; i < static_cast<int>(meshes.size()); i++)
    {
        meshes[i].Shutdown();
    }
    for (int i = 0; i < static_cast<int>(materials.size()); i++)
    {
        materials[i].Shutdown();
    }
    meshes.clear();
    materials.clear();
}
