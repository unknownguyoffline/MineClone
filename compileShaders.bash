cd Shaders
glslc main.vert -o main.vert.spv
glslc main.frag -o main.frag.spv

glslc crosshair.vert -o crosshair.vert.spv
glslc crosshair.frag -o crosshair.frag.spv

glslc skybox.vert -o skybox.vert.spv
glslc skybox.frag -o skybox.frag.spv

glslc deferred.vert -o deferred.vert.spv
glslc deferred.frag -o deferred.frag.spv

glslc deferredCombine.vert -o deferredCombine.vert.spv
glslc deferredCombine.frag -o deferredCombine.frag.spv
