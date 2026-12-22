local M = {}

---@param path string
---@return string
M.readfile = function(path)
	if not path then
		print("[LUA] readfile got nil for path")
		return ""
	end
	local file = io.open(path, "rb")
	if not file then
		print("[LUA] Failed to open file: " .. path)
		return ""
	end
	return file:read("*a")
end

return M
