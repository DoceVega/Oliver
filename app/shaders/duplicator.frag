uniform sampler2D tex_in;
uniform int mode_in;
uniform int count_in;
uniform int columns_in;
uniform vec2 offset_in;
uniform float radius_in;
uniform float rotation_in;
uniform float scale_in;
uniform vec2 resolution_in;

in vec2 ove_texcoord;
out vec4 frag_color;

void main(void) {
    int count = clamp(count_in, 1, 100);
    int columns = max(columns_in, 1);
    vec2 pixel = ove_texcoord * resolution_in - resolution_in * 0.5;
    vec4 result = vec4(0.0);

    // Front to back, so we can stop as soon as the pixel is opaque
    for (int i = count - 1; i >= 0 && result.a < 0.999; i--) {
        float n = float(i);
        vec2 center;

        if (mode_in == 1) {
            int rows = (count + columns - 1) / columns;
            center = (vec2(float(i % columns), float(i / columns))
                      - vec2(float(min(columns, count) - 1), float(rows - 1)) * 0.5) * offset_in;
        } else if (mode_in == 2) {
            float a = 6.28318530718 * n / float(count);
            center = vec2(cos(a), sin(a)) * radius_in;
        } else {
            center = (n - float(count - 1) * 0.5) * offset_in;
        }

        float angle = radians(rotation_in) * n;
        float scale = max(pow(max(scale_in, 0.01), n), 0.0001);
        vec2 d = pixel - center;
        d = vec2(cos(angle) * d.x + sin(angle) * d.y, cos(angle) * d.y - sin(angle) * d.x) / scale;
        vec2 uv = d / resolution_in + 0.5;

        if (uv.x >= 0.0 && uv.x <= 1.0 && uv.y >= 0.0 && uv.y <= 1.0) {
            // Premultiplied "under" blend
            result += textureLod(tex_in, uv, 0.0) * (1.0 - result.a);
        }
    }

    frag_color = result;
}
