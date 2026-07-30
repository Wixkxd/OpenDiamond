// Wii U GX2 用 GLSL
#version 430

layout(location = 0) in vec2 TexCoords;
layout(location = 0) out vec4 FragColor;

layout(binding = 0) uniform sampler2D colorTexture;
layout(binding = 1) uniform sampler2D velocityTexture;

void main() {
    vec2 velocity = texture(velocityTexture, TexCoords).xy;
    vec4 color = vec4(0.0);
    
    const int samples = 10;
    const float weight = 1.0 / float(samples);
    
    for(int i = 0; i < samples; i++) {
        vec2 offset = velocity * (float(i) / float(samples));
        color += texture(colorTexture, TexCoords - offset) * weight;
    }

    FragColor = color;
}
