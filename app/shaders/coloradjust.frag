uniform sampler2D tex_in;
uniform float brightness_in;
uniform float contrast_in;
uniform float saturation_in;
uniform float hue_in;

in vec2 ove_texcoord;
out vec4 frag_color;

void main(void) {
    vec4 c = texture(tex_in, ove_texcoord);
    vec3 rgb = c.a > 0.0 ? c.rgb / c.a : c.rgb;

    // Contrast pivots on middle grey, since the pipeline is linear
    rgb = (rgb - 0.18) * contrast_in + 0.18 + brightness_in;

    float luma = dot(rgb, vec3(0.2126, 0.7152, 0.0722));
    rgb = mix(vec3(luma), rgb, saturation_in);

    // Rotate around the grey axis
    float a = radians(hue_in);
    vec3 k = vec3(0.57735026919);
    rgb = rgb * cos(a) + cross(k, rgb) * sin(a) + k * dot(k, rgb) * (1.0 - cos(a));

    rgb = max(rgb, 0.0);
    frag_color = vec4(c.a > 0.0 ? rgb * c.a : rgb, c.a);
}
