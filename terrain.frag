#version 330 core

in vec3 vWorldPos;
out vec4 FragColor;

uniform float uMinHeight;
uniform float uMaxHeight;
uniform float uSeaLevel;

void main()
{
    float h = vWorldPos.y;

    vec3 color;

    if (h < uSeaLevel)
    {
        // Water: deeper = darker blue
        float depth = clamp((uSeaLevel - h) / (uSeaLevel - uMinHeight + 0.0001), 0.0, 1.0);
        vec3 shallow = vec3(0.0, 0.4, 0.7);
        vec3 deep    = vec3(0.0, 0.05, 0.2);
        color = mix(shallow, deep, depth);
    }
    else
    {
        // Normalize [seaLevel, maxHeight] to [0,1]
        float t = clamp((h - uSeaLevel) / (uMaxHeight - uSeaLevel + 0.0001), 0.0, 1.0);

        vec3 beach = vec3(0.8, 0.75, 0.55);
        vec3 grass = vec3(0.2, 0.6, 0.25);
        vec3 rock  = vec3(0.5, 0.5, 0.5);
        vec3 snow  = vec3(0.9, 0.9, 0.95);

        if (t < 0.25)
        {
            // beach -> grass
            float k = t / 0.25;
            color = mix(beach, grass, k);
        }
        else if (t < 0.6)
        {
            // grass -> rock
            float k = (t - 0.25) / (0.6 - 0.25);
            color = mix(grass, rock, k);
        }
        else
        {
            // rock -> snow
            float k = (t - 0.6) / (1.0 - 0.6);
            color = mix(rock, snow, k);
        }
    }

    FragColor = vec4(color, 1.0);
}
