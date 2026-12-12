# Milestone 9 design notes:
Get some basic lighting

## What problem are we solving:
Adding lighing to the engine, this will all be done in a shader, just passing uniforms in to the shader.

## What are the requirements:

## What are the constraints:

## What classes will be added:

## Who owns the class:

## General class interface:


## Why did I choose this design:

## What should this class not know:


### Checklist
Add ambient
Add diffuse
Add specular

## Modifications to the original plan.
Added in ImGui to test things out.
This involved adding a editorUI class and a rendererSettings header. 
settings get modified in the editor but the renderer can use the values to pass to shaders or modify other values.
