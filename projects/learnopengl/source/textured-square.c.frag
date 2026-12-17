#version 460 core

uniform sampler2D T0;

in vec3 fs_color;
in vec2 fs_uv;

out vec4 color;

void
main()
{
	color = texture(T0, fs_uv);
}
