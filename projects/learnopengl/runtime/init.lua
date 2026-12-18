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
