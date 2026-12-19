# Milestone 9 design notes:
Model class

## What problem are we solving:
Being able to load models that contain multiple mesh and handle materials since we have a materials class now.

## What are the requirements:
Be able to load a model that has multiple mesh and has materials

## What are the constraints:


## What classes will be added:
Model

## Who owns the class:
Renderer will own it and pass in files and bind it and draw it.

## General class interface:
basically the same as mesh, but within the loadObj file we have a loop to go over all mesh in the file

## Why did I choose this design:
Keep it simialr to what works for us now but small modifications.

## What should this class not know:
It gets passed in files and then stores the information for the renderer to draw. 

### Checklist


## Modifications to the original plan.
modified texture, shader to allow for diffuse maps in materials
