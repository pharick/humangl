#version 400

// in vec4 fragColor;
in vec3 modelPos;

out vec4 outputColor;

void main()
{
    // Vary brightness based on model position
    // Top faces brighter, bottom darker, sides vary
    float brightness = 0.85 + 0.5 * modelPos.y + 0.05 * modelPos.x + 0.05 * modelPos.z;
    vec4 fragColor = vec4(1.0, 0.0, 0.0, 1.0);
    outputColor = vec4(fragColor.rgb * brightness, fragColor.a);
}
