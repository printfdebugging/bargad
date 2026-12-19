local H = require("helpers")

TS = 0 -- textured_square
RC = 1 -- rotating_cube

P = RC

if VERT_SHADER_PATH then
	VERT_SHADER_SOURCE = H.readfile(VERT_SHADER_PATH)
end

if FRAG_SHADER_PATH then
	FRAG_SHADER_SOURCE = H.readfile(FRAG_SHADER_PATH)
end

-- stylua: ignore start

rotating_cube_translate       = { 0.0, 0.0, -500.0 }
rotating_cube_rotation_axis   = { 1.0, 1.0, 0.0 }
rotating_cube_rotation_speed  = 40.0
rotating_cube_scale           = { 100.0, 100.0, 100.0 }

rotating_cube_ortho_enable    = true
rotating_cube_ortho_left      = -600
rotating_cube_ortho_right     = 600
rotating_cube_ortho_bottom    = -300
rotating_cube_ortho_top       = 300
rotating_cube_ortho_near      = 1
rotating_cube_ortho_far       = 1000

rotating_cube_persp_near      = 0.1
rotating_cube_persp_far       = 100
rotating_cube_persp_angle     = 45.0

rotating_cube_T0_PATH         = PROJECT_ASSETS .. "bargad.png"

-- stylua: ignore end
