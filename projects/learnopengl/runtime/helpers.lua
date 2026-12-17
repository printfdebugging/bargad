local M = {}

M.readfile = function(path)
	local file = io.open(path, "rb")
	if not file then
		print("[LUA] Failed to open file: " .. path)
		return nil
	end
	return file:read("*a")
end

return M
