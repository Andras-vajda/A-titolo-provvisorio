local lfs = require("lfs")

local function get_csv_files(folder)
    local files = {}
    for file in lfs.dir(folder) do
        if file:match("%.csv$") then
            table.insert(files, file)
        end
    end
    table.sort(files)
    return files
end

local function parse_csv_files(folder)
    local lut = {}
    local terne = {}
    
    for _, file in ipairs(get_csv_files(folder)) do
        local path = folder .. "/" .. file
        local f = io.open(path, "r")
        local header = f:read("*l")
        local fields = {}
        for v in header:gmatch("[^,]+") do table.insert(fields, v) end
        local v, td = tonumber(fields[4]), tonumber(fields[5])
        assert(v >= 7 and v <= 99 and v ~= 9 and not terne[v])
        assert((v%6 == 1 or v%6 == 3) and td == math.floor(v/6))
        table.insert(lut, {v, td})
        terne[v] = {}
        
        for line in f:lines() do
            local values = {}
            local a,b,c = line:match("^(%d+),(%d+),(%d+)%s*$")
            assert(a and b and c)
            values = {tonumber(a),tonumber(b),tonumber(c)}
            table.insert(terne[v], values)
        end
        f:close()
        assert(#terne[v] == td)
    end
    assert(#lut > 0)
    table.sort(lut, function(a,b) return a[1] < b[1] end)
    return lut, terne
end

local function generate_c_header(lut, terne, output_file)
    local f = io.open(output_file, "w")
    f:write([[#ifndef _STS_Cyclic_h_
 #define _STS_Cyclic_h_

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>
#include <string.h>

#define MOD(a, b) (((a) % (b) + (b)) % (b))
#define INFTY UINT_MAX

#define MAX_V 100
#define MAX_TERNE 2000
#define MAX_DIFF 16
]])
    f:write("#define MAX_LUT " .. #lut .. "\n")
    f:write("const unsigned int LUT[MAX_LUT][2] = {\n")
    for _, entry in ipairs(lut) do
        f:write(string.format("   {%d, %d},\n", entry[1], entry[2]))
    end
    f:write("};\n\n")

    f:write("typedef struct { unsigned int a, b, c; } Terna_t;\n\n")
    f:write("const Terna_t TERNE_PELTESOHN[MAX_LUT][MAX_DIFF] = {\n")
    for _, entry in ipairs(lut) do
        local v = entry[1]
        f:write(string.format("   // v = %d\n   {", v))
        for _, t in ipairs(terne[v]) do
            f:write(string.format("{%d, %d, %d}, ", t[1], t[2], t[3]))
        end
        f:write("},\n")
    end
    f:write("};\n\n#endif\n")
    f:close()
end

local folder_path = "./data"
local lut, terne = parse_csv_files(folder_path)
generate_c_header(lut, terne, "STSC_LUT.h")
print("STSC_LUT.h generato con successo!")
