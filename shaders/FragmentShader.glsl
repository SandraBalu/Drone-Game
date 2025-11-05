#version 330

in vec3 frag_normal;
in float height;

layout(location = 0) out vec4 out_color;

void main()
{
    vec3 grassColor = vec3(0.2, 0.5, 0.1);
    vec3 dirtColor = vec3(0.6, 0.4, 0.2);
    vec3 peakColor = vec3(0.5, 0.3, 0.1);

    vec3 terrainColor = mix(grassColor, dirtColor, height * 0.9);
    terrainColor = mix(terrainColor, peakColor, height * 0.9);

    vec3 lightDir = normalize(vec3(1.0, 1.0, 0.0));
    float diffuse = max(dot(frag_normal, lightDir), 0.0);
    float ambient = 0.5;

    vec3 finalColor = terrainColor * (ambient + diffuse * 0.4);
    out_color = vec4(finalColor, 1.0);
}