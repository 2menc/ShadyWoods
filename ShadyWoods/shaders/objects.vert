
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

uniform vec3 uLightPosition;
uniform vec3 uCameraPosition;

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
out float vGouraudDiffuse;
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
    // D. DIRECTIONS NEEDED FOR LIGHTING
    // ========================================================

    // Direction from the vertex to the light.
    vec3 L = normalize(uLightPosition - world.xyz);

    // Direction from the vertex to the camera.
    vec3 V = normalize(uCameraPosition - world.xyz);

    // Ideal reflection direction.
    // reflect() needs the incident direction -L.
    vec3 R = reflect(-L, N);


    // ========================================================
    // E. DIFFUSE TERM - LAMBERT'S LAW
    // ========================================================

    // N and L are normalized:
    // dot(N,L) = cos(theta).
    //
    // Clamping to zero removes direct light
    // on surfaces facing away from the light.

    float lambert = max(dot(N, L), 0.0);


    // ========================================================
    // F. SPECULAR TERM - PHONG MODEL
    // ========================================================

    float specular = 0.0;

    // The specular highlight is evaluated only when
    // the surface is directly lit.
    if (lambert > 0.0)
    {
        float cosAlpha = max(dot(R, V), 0.0);

        specular = pow(
            cosAlpha,
            max(uShininess, 1.0)
        );
    }


    // ========================================================
    // G. COMBINING THE TERMS FOR GOURAUD
    // ========================================================

    // Empirical light intensity parameters.
    const float ambientIntensity  = 0.18;
    const float diffuseIntensity  = 0.82;
    const float specularIntensity = 0.40;

    // Ambient and diffuse terms.
    vGouraudDiffuse =
        ambientIntensity +
        diffuseIntensity * lambert;

    // Specular term.
    vGouraudSpecular =
        specularIntensity *
        uSpecularColor *
        specular;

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
