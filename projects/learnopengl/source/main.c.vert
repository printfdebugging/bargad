#version 460 core

layout(std140) uniform ShaderUniforms
{
	mat4 M, V, P;
	float NEAR, FAR;
};

in vec3 position;
in vec3 color;
in vec2 uv;

out vec3 fs_color;
out vec2 fs_uv;

void
main()
{
	gl_Position = P * V * M * vec4(position.xyz, 1.0);
	fs_color = color;
	fs_uv = uv;
}
