#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aOffset;

uniform vec2 gridSize;  // total width and height

void main()
{
      // 1. convert frid index (offset) + vert position to 0.0 - 1.0 range 
      // 2. normalize (*2 and -1)
      float x = ((aOffset.x + aPos.x) / gridSize.x) * 2.0 - 1.0;
      float y = ((aOffset.y + aPos.y) / gridSize.y) * 2.0 - 1.0;

      // flkp y, because OPENGL treates bottom as -1.0 
      gl_Position = vec4(x, -y, 0.0, 1.0);
}
