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
        VertexLayout layout;
        layout.AddFloat(3); // pos
        layout.AddFloat(2); // tex
        layout.AddFloat(3); // normal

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
