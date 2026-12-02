
#version 330 core

in vec2 TexCoord;
in vec3 FragPos;
in vec3 Normal;

out vec4 FragColor;

uniform sampler2D planetTexture;
uniform bool useTexture;
uniform vec3 objectColor;
uniform bool isSun;

uniform vec3 lightPositions[2];
uniform vec3 lightColors[2];

void main()
{
    vec3 baseColor = objectColor;

    if (useTexture)
        baseColor = texture(planetTexture, TexCoord).rgb;

    if (isSun)
    {
        FragColor = vec4(baseColor, 1.0);
        return;
    }

    vec3 norm = normalize(Normal);
    vec3 lighting = vec3(0.20);

    for (int i = 0; i < 2; i++)
    {
        vec3 lightDirection = lightPositions[i] - FragPos;

        float distance = length(lightDirection);
        lightDirection = normalize(lightDirection);

        float diffuse = max(dot(norm, lightDirection), 0.0);

        float attenuation = 1.0 /
            (1.0 + 0.01 * distance + 0.0005 * distance * distance);

        lighting += lightColors[i] * diffuse * attenuation;
    }

    FragColor = vec4(baseColor * lighting, 1.0);
}
