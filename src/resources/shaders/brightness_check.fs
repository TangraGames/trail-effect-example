#version 330 core

uniform sampler2D texture0;  // Input texture to sample from
in vec2 fragTexCoord;       // Fragment texture (pixel) coordinates. Comes from raylib vertex shader.
out vec4 FragColor;

void main() {
    vec4 color = texture(texture0, fragTexCoord);
    float brightness = dot(color.rgb, vec3(0.2126, 0.7152, 0.0722)); // Calculate brightness using luminance formula
    FragColor = brightness > 0.6 ? vec4(color.rgb, 1.0) : vec4(0.0, 0.0, 0.0, 1.0); // Apply threshold
}