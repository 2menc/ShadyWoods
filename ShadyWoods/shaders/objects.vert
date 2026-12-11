
#version 330 core

// ============================================================
// 1. VERTEX ATTRIBUTES
//    Received from the VBOs bound to the VAO.
// ============================================================

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec4 aColor;
layout(location = 2) in vec3 aNormal;
layout(location = 3) in vec2 aTexCoord;


// ============================================================
// 2. TRANSFORMATION MATRICES
// ============================================================

uniform mat4 uModel;       // Local frame -> world
uniform mat4 uView;        // World -> camera
uniform mat4 uProjection;  // Camera -> clip space


// ============================================================
// 3. LIGHTING AND MATERIAL PARAMETERS
// ============================================================

uniform vec3 uCameraPosition;

// Same light array as the fragment shader (the struct must be identical).
struct Light {
    int type;        // 0 = point, 1 = directional
    vec3 position;   // for point lights
    vec3 direction;  // for directional lights: where the rays travel
    vec3 color;
    float intensity;
    float constant;  // attenuation = 1 / (c + l*d + q*d^2)
    float linear;
    float quadratic;
};

#define MAX_LIGHTS 8
uniform Light uLights[MAX_LIGHTS];
uniform int uNumLights;
uniform float uAmbientIntensity;
uniform int uSpecularModel;   // 0 = Phong, 1 = Blinn-Phong

uniform vec3 uSpecularColor;
uniform float uShininess;

uniform vec3 uObjectColor;
uniform int uUseUniformColor;


// ============================================================
// 4. OUTPUTS TO THE FRAGMENT SHADER
// ============================================================

out vec4 vertexColor;
out vec2 vUV;

out vec3 vNormal;
out vec3 vWorldPosition;

// Results of Gouraud lighting.
out vec3 vGouraudDiffuse;   // ambient + sum of the diffuse light colors
out vec3 vGouraudSpecular;
out vec3 vGouraudColor;


void main()
{
    // ========================================================
    // A. POSITION TRANSFORM
    // ========================================================

    // Vertex position in world space.
    vec4 world = uModel * vec4(aPosition, 1.0);

    // Final position in clip space.
    gl_Position = uProjection * uView * world;

    // The world position is needed for lighting.
    vWorldPosition = world.xyz;


    // ========================================================
    // B. COLOR AND TEXTURE COORDINATES
    // ========================================================

    vertexColor = aColor;

    // UV coordinates are interpolated over the triangles.
    vUV = aTexCoord;


    // ========================================================
    // C. NORMAL TRANSFORM
    // ========================================================

    // The normal must stay perpendicular to the surface.
    // The normal matrix also handles non-uniform scaling.
    mat3 normalMatrix =
        transpose(inverse(mat3(uModel)));

    // Normal in world space.
    vec3 N = normalize(normalMatrix * aNormal);

    // Pass it to the fragment shader.
    vNormal = N;


    // ========================================================
    // D. GOURAUD LIGHTING
    //    Same lights as the fragment shader, evaluated once per
    //    vertex; the GPU then interpolates the result.
    // ========================================================

    vec3 V = normalize(uCameraPosition - world.xyz);

    vec3 diffuseSum = vec3(uAmbientIntensity);
    vec3 specularSum = vec3(0.0);

    for (int i = 0; i < uNumLights; ++i)
    {
        vec3 L;
        float attenuation = 1.0;

        if (uLights[i].type == 1) {
            // Directional (moon): same direction everywhere.
            L = normalize(-uLights[i].direction);
        } else {
            // Point (lantern): direction and distance from the vertex.
            vec3 toLight = uLights[i].position - world.xyz;
            float d = length(toLight);
            L = toLight / d;
            attenuation = 1.0 / (uLights[i].constant + uLights[i].linear * d
                                 + uLights[i].quadratic * d * d);
        }

        vec3 radiance = uLights[i].color * uLights[i].intensity * attenuation;

        // Lambert: cos(theta) between normal and light direction.
        float lambert = max(dot(N, L), 0.0);
        diffuseSum += radiance * lambert;

        if (lambert > 0.0) {
            float specular;
            if (uSpecularModel == 1) {
                vec3 H = normalize(L + V);   // Blinn-Phong
                specular = pow(max(dot(N, H), 0.0), max(uShininess, 1.0));
            } else {
                vec3 R = reflect(-L, N);     // Phong
                specular = pow(max(dot(R, V), 0.0), max(uShininess, 1.0));
            }
            specularSum += radiance * uSpecularColor * specular;
        }
    }

    vGouraudDiffuse = diffuseSum;
    vGouraudSpecular = specularSum;

    // Base color associated with the vertex.
    // Chooses the base color to use
    // for Gouraud lighting.

    if (uUseUniformColor != 0)
    {
        // Use the uniform color assigned to the object.
        // Every vertex gets the same color.
        vGouraudColor = uObjectColor;
    }
    else
    {
        // Use the color of the single vertex,
        // read from the color VBO.
        vGouraudColor = aColor.rgb;
    }
}
