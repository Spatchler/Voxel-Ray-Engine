#version 460 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D tex;
uniform vec2 uScreenSize;

const int blurSize = 20;

// Simple ACES filmic tone mapping in your display shader
// This function is made by AI
vec3 aces(vec3 x) {
    return clamp((x * (2.51 * x + 0.03)) / (x * (2.43 * x + 0.59) + 0.14), 0.0, 1.0);
}

void main() {
    vec4 texCol = texture(tex, TexCoords);
    // Gamma correction
    texCol.rgb = aces(texCol.rgb);
    texCol.rgb = pow(texCol.rgb, vec3(1.0/2.2));
    gl_FragDepth = texCol.a;
    FragColor = vec4(texCol.rgb, 1.0);

    // Blur -------------------------------------------------
    // ivec2 p = ivec2(TexCoords * uScreenSize);
    // int halfBlurSize = blurSize / 2;

    // vec4 avgValue = vec4(0.0, 0.0, 0.0, 0.0);
    
    // // Take the central sample first
    // // avgValue += texelFetch(tex, p, 0);

    // // Go through the remaining 8 vertical samples (4 on each side of the center)
    // for (int y = p.y - halfBlurSize; y < p.y + halfBlurSize; ++y) for (int x = p.x - halfBlurSize; x < p.x + halfBlurSize; ++x)
    //     avgValue += texelFetch(tex, ivec2(x, y), 0);

    // vec4 texCol = texture(tex, TexCoords);
    // gl_FragDepth = texCol.a;
    // FragColor = avgValue / (blurSize * blurSize);

    // Render depth -----------------------------------------
    // texCol.a = ( 2.0 * 0.1 ) / ( 10000.0 + 0.1 - texCol.a * ( 10000.0 - 0.1 ) );
    // texCol.a *= 10.0;
    // FragColor = vec4(texCol.aaa, 1.0);
}

