#version 330

layout(location = 0) in vec3 v_position;
layout(location = 1) in vec3 v_normal;
layout(location = 2) in vec3 v_color;
layout(location = 3) in vec2 v_texture_coord;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

out vec3 frag_normal;
out float height;

float rand(vec2 co) {
    return fract(sin(dot(co.xy, vec2(12.9898, 78.233))) * 43758.5453);
}

float noise(vec2 p) {
    vec2 ip = floor(p);
    vec2 u = fract(p);
    u = u * u * (3.0 - 2.0 * u);

    // Interpoleaza intre cele 4 colturi ale celulei
    // Foloseste mix() pentru interpolare biliniara
    float res = mix(
    mix(rand(ip), rand(ip + vec2(1.0, 0.0)), u.x),
    mix(rand(ip + vec2(0.0, 1.0)), rand(ip + vec2(1.0, 1.0)), u.x),
    u.y);
    return res;
}

// Combina multiple octave de noise pentru detalii la diferite scale
float octaveNoise(vec2 p) {
    float total = 0.0;
    float frequency = 0.3;
    float amplitude = 0.5;
    float maxValue = 0.0;

    // Adauga 4 octave de noise
    for(int i = 0; i < 4; i++) {
        total += noise(p * frequency) * amplitude;
        maxValue += amplitude;
        frequency *= 2.0;
        amplitude *= 0.5;
    }

    return total / maxValue;
}

void main()
{

    vec3 pos = v_position;
    float noiseVal = octaveNoise(pos.xz);
    pos.y += noiseVal;
    height = noiseVal;

    // Calculeaza normalele pentru iluminare
    vec3 normal = v_normal;
    if (pos.y > 0.01) {
        float eps = 0.01;
        float heightL = noise((pos.xz - vec2(eps, 0)) * 0.3);
        float heightR = noise((pos.xz + vec2(eps, 0)) * 0.3);
        float heightD = noise((pos.xz - vec2(0, eps)) * 0.3);
        float heightU = noise((pos.xz + vec2(0, eps)) * 0.3);
        normal = normalize(vec3(heightL - heightR, 2.0 * eps, heightD - heightU));
    }

    frag_normal = normalize(normal);
    gl_Position = Projection * View * Model * vec4(pos, 1.0);
}
