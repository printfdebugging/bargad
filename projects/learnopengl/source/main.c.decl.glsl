#version 460 core

layout(std140) uniform ShaderUniforms
{
	mat4 M, V, P;
	float NEAR, FAR;
};

uniform sampler2D T0;

const uint shader_type_model = 0;
