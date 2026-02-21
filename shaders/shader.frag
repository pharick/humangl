#version 400

uniform vec3 color;

in vec3 modelPos;

out vec4 outputColor;

void main()
{
    // Vary brightness based on model position
    // Top faces brighter, bottom darker, sides vary
    float brightness = 0.85 + 0.3 * modelPos.y + 0.05 * modelPos.x + 0.05 * modelPos.z;
    outputColor = vec4(color * brightness, 1.0);
}
