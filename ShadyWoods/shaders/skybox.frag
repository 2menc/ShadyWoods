#version 330 core
in vec3 vDirection;
out vec4 FragColor;
uniform samplerCube uSkybox;
uniform vec3 uTint;

void main() {
    vec3 sky = texture(uSkybox, normalize(vDirection)).rgb;
    FragColor = vec4(sky * uTint, 1.0);
}
