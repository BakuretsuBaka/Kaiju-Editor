#version 330 core
in vec2 uv;

uniform vec4 color;
uniform sampler2D image;
uniform sampler2D ext;
uniform float time;

out vec4 fragColor;

void main() {
    vec2 newuv = uv;
    float ratioX = uv.x / 6.40625;
    float rate = 1 / 8000.0;
    newuv.y += 0.3 * (-2.0 * newuv.y + 1.0) * ratioX * (ratioX - 1.0);
    vec2 offset = vec2(newuv.x - (time * rate), newuv.y + time * rate);
    vec4 c = texture(image, offset);
    vec4 bottom = vec4(208.0/255, 208.0/255, 220.0/255, 1) * color;
    vec4 top = vec4(236.0/255, 236.0/255, 241.0/255, 1) * color;
    vec4 gradient = bottom * (1 - (newuv.y / 3.75)) + top * newuv.y / 3.75;
    vec4 fixedTexture = texture(ext, newuv);
    vec4 opaque = mix(c, fixedTexture, 0.5);
    opaque.a = opaque.r;
    opaque.rgb = vec3(color);
    fragColor = vec4(mix(gradient.rgb, opaque.rgb, opaque.a), gradient.a + opaque.a);
};
