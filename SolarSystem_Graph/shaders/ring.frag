#version 330 core

in vec2 TexCoord;
out vec4 FragColor;

uniform sampler2D ringTexture;

void main()
{
    vec4 texColor = texture(ringTexture, TexCoord);

    if (texColor.a < 0.01)
        discard;

    FragColor = vec4(
        vec3(0.85, 0.75, 0.58),
        texColor.a
    );
}