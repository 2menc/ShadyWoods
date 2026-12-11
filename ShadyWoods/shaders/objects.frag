
#version 330 core

// ============================================================
// 1. DATA INTERPOLATED FROM THE VERTEX SHADER
// ============================================================

in vec4 vertexColor;
in vec2 vUV;

in vec3 vNormal;
in vec3 vWorldPosition;

in vec3 vGouraudDiffuse;
in vec3 vGouraudSpecular;
in vec3 vGouraudColor;


// Final fragment color.
out vec4 FragColor;


// ============================================================
// 2. MATERIAL PARAMETERS
// ============================================================

uniform vec3 uObjectColor;
uniform int uUseUniformColor;

uniform vec3 uDiffuseColor;
uniform vec3 uSpecularColor;
uniform float uShininess;


// ============================================================
// 3. TEXTURE PARAMETERS
// ============================================================

uniform int uUseTexture;
uniform sampler2D uDiffuseTexture;

// Number of repetitions along U and V.
uniform vec2 uUvTiling;


// ============================================================
// 4. LIGHTING PARAMETERS
// ============================================================

uniform int uLighting;

// 0 = Flat
// 1 = Gouraud
// 2 = Phong
uniform int uShadingMode;

uniform vec3 uCameraPosition;

// moon lighting
struct Light {
    int type;   // 0 = point, 1 = directional
    vec3 position;  // for point lights
    vec3 direction; // for directional lights: where the rays travel
    vec3 color;
    float intensity;
    float constant;
    float linear;
    float quadratic;
};

#define MAX_LIGHTS 8
uniform Light uLights[MAX_LIGHTS];
uniform int uNumLights;
uniform float uAmbientIntensity;
uniform int uSpecularModel;   // 0 = Phong, 1 = Blinn-Phong

// Diffuse + specular contribution of a single light at point P.
vec3 computeLight(Light light, vec3 N, vec3 V, vec3 P, vec3 baseColor)
{
    vec3 L;
    float attenuation = 1.0;

    if (light.type == 1) {
        // Directional (moon): same direction everywhere, no attenuation.
        L = normalize(-light.direction);
    } else {
        // Point (lantern): direction and distance depend on the fragment.
        vec3 toLight = light.position - P;
        float d = length(toLight);
        L = toLight / d;
        attenuation = 1.0 / (light.constant + light.linear * d + light.quadratic * d * d);
    }

    float lambert = max(dot(N, L), 0.0);

    float specular = 0.0;
    if (lambert > 0.0) {
        if (uSpecularModel == 1) {
            vec3 H = normalize(L + V);                       // Blinn-Phong
            specular = pow(max(dot(N, H), 0.0), max(uShininess, 1.0));
        } else {
            vec3 R = reflect(-L, N);                         // Phong
            specular = pow(max(dot(R, V), 0.0), max(uShininess, 1.0));
        }
    }

    vec3 radiance = light.color * light.intensity * attenuation;
    return radiance * (baseColor * lambert + uSpecularColor * specular);
}

void main()
{
    // ========================================================
    // A. BASE COLOR
    // ========================================================

    // Choose between the uniform object color
    // and the color interpolated from the vertices.
    vec4 base;

    if (uUseUniformColor != 0)
    {
        base = vec4(uObjectColor, vertexColor.a);
    }
    else
    {
        base = vertexColor;
    }

    // The diffuse color of the material modulates the color.
    base.rgb *= uDiffuseColor;


    // ========================================================
    // B. TEXTURE
    // ========================================================

    if (uUseTexture != 0)
    {
        // Texture tiling along U and V.
        vec2 uv = vUV * uUvTiling;

        // Texture sampling.
        vec4 texColor = texture(uDiffuseTexture, uv);

        // Modulate the base color.
        base *= texColor;
    }


    // ========================================================
    // C. MATERIAL WITHOUT LIGHTING
    // ========================================================

    if (uLighting == 0)
    {
        FragColor = base;
        return;
    }


    // ========================================================
    // D. LIGHT TERMS INITIALIZATION
    // ========================================================

    // Gouraud: the lights were computed at the vertices and interpolated
    if (uShadingMode == 1) {
        FragColor = vec4(base.rgb * vGouraudDiffuse + vGouraudSpecular, base.a);
        return;
    }

    // Phong: interpolated normal. Flat: geometric normal of the triangle
    vec3 N = normalize(vNormal);
    if (uShadingMode == 0) {
        N = normalize(cross(dFdx(vWorldPosition), dFdy(vWorldPosition)));
        if (dot(N, vNormal) < 0.0) N = -N;
    }

    vec3 V = normalize(uCameraPosition - vWorldPosition);

    // Ambient once, then the sum of every light
    vec3 color = base.rgb * uAmbientIntensity;
    for (int i = 0; i < uNumLights; ++i)
        color += computeLight(uLights[i], N, V, vWorldPosition, base.rgb);

    FragColor = vec4(color, base.a);

    // Ambient once, then the sum of every light
    vec3 finalColor = base.rgb * uAmbientIntensity;
    for (int i = 0; i < uNumLights; ++i)
        finalColor += computeLight(uLights[i], N, V, vWorldPosition, base.rgb);

    FragColor = vec4(finalColor, base.a);
}