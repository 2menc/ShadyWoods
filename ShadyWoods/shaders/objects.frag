
#version 330 core

// ============================================================
// 1. DATA INTERPOLATED FROM THE VERTEX SHADER
// ============================================================

in vec4 vertexColor;
in vec2 vUV;

in vec3 vNormal;
in vec3 vWorldPosition;

in float vGouraudDiffuse;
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
uniform vec3 uLightPosition;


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

    float lightFactor = 1.0;
    vec3 specularColor = vec3(0.0);


    // ========================================================
    // E. GOURAUD SHADING
    // ========================================================

    if (uShadingMode == 1)
    {
        // The terms were computed at the vertices.
        // Here the values interpolated by the GPU
        // during rasterization are used.

        lightFactor = vGouraudDiffuse;

        specularColor = vGouraudSpecular;
    }
    else
    {
        // ====================================================
        // F. FLAT OR PHONG SHADING
        // ====================================================

        // Interpolated and renormalized normal.
        vec3 N = normalize(vNormal);

        if (uShadingMode == 0)
        {
            // FLAT:
            // geometric normal obtained from the derivatives
            // of the world position over the triangle.
            N = normalize(
                cross(
                    dFdx(vWorldPosition),
                    dFdy(vWorldPosition)
                )
            );

            // Align it with the orientation of the model normals.
            if (dot(N, vNormal) < 0.0)
                N = -N;
        }

        // Phong uses the interpolated normal.
        // Flat uses the geometric one.


        // ====================================================
        // G. LIGHT AND VIEWER DIRECTIONS
        // ====================================================

        // From the fragment to the light.
        vec3 L = normalize(
            uLightPosition - vWorldPosition
        );

        // From the fragment to the camera.
        vec3 V = normalize(
            uCameraPosition - vWorldPosition
        );

        // Ideal reflection direction.
        vec3 R = reflect(-L, N);


        // ====================================================
        // H. DIFFUSE TERM
        // ====================================================

        float lambert = max(dot(N, L), 0.0);


        // ====================================================
        // I. SPECULAR TERM
        // ====================================================

        float specular = 0.0;

        if (lambert > 0.0)
        {
            float cosAlpha = max(dot(R, V), 0.0);

            specular = pow(
                cosAlpha,
                max(uShininess, 1.0)
            );
        }


        // ====================================================
        // L. COMBINING THE LIGHTING
        // ====================================================

        const float ambientIntensity  = 0.18;
        const float diffuseIntensity  = 0.82;
        const float specularIntensity = 0.40;

        // Ambient light + diffuse light.
        lightFactor =
            ambientIntensity +
            diffuseIntensity * lambert;

        // Specular reflection.
        specularColor =
            specularIntensity *
            uSpecularColor *
            specular;
    }


    // ========================================================
    // M. FINAL COLOR
    // ========================================================

    vec3 finalColor =
        base.rgb * lightFactor +
        specularColor;

    FragColor = vec4(finalColor, base.a);
}
