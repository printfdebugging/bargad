#version 460 core

uniform sampler2D T0;
uniform float NEAR;
uniform float FAR;

in vec3 fs_color;
in vec2 fs_uv;

out vec4 color;

void
fs_OutlineColor()
{
	color = vec4(0.04, 0.28, 0.26, 1.0);
}

float
fs_LinearizeDepth(float near, float far, float depth)
{
	float z = depth * 2.0 - 1.0;
	return (2.0 * near * far) / (far + near - z * (far - near));
}

void
main()
{
	color = texture(T0, fs_uv);
}
