local H = require("helpers")
local GL = require("gl")

if VERT_SHADER_PATH then
	VERT_SHADER_SOURCE = H.readfile(VERT_SHADER_PATH)
end

if FRAG_SHADER_PATH then
	FRAG_SHADER_SOURCE = H.readfile(FRAG_SHADER_PATH)
end

if OUTLINE_FRAG_SHADER_PATH then
	OUTLINE_FRAG_SHADER_SOURCE = H.readfile(OUTLINE_FRAG_SHADER_PATH)
end

-- stylua: ignore start

translate       = { 0.0, 0.0, -5.0 }
rotation_axis   = { 1.0, 1.0, 0.0 }
rotation_speed  = 40.0
scale           = { 1.0, 1.0, 1.0 }

ortho_enable    = false
ortho_left      = -600
ortho_right     = 600
ortho_bottom    = -300
ortho_top       = 300
ortho_near      = 1
ortho_far       = 1000

persp_near      = 0.1
persp_far       = 1000
persp_angle     = 45.0

camera_position         = { 0.0, 0.0,  3.0 }
camera_up               = { 0.0, 1.0,  0.0 }
camera_front            = { 0.0, 0.0, -1.0 }
camera_speed            = 5
camera_pitch            = 0.0
camera_yaw              = -90.0
camera_sensitivity      = 0.1

opengl_options              = GL.DEPTH_TEST | GL.STENCIL_TEST
opengl_depth_function       = GL.LESS
opengl_clear_parameters     = GL.COLOR_BUFFER_BIT | GL.DEPTH_BUFFER_BIT | GL.STENCIL_BUFFER_BIT

T0_PATH         = PROJECT_ASSETS .. "bargad.png"

-- stylua: ignore end
