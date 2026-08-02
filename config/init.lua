column_padding = 2

art = {
  source = "./logos/logo.txt"
}

local function rgb(r, g, b, text)
  return string.format("\27[38;2;%d;%d;%dm%s\27[0m", r, g, b, text)
end

-- green at 0%, yellow at 50%, red at 100%
local function heat_color(pct, text)
    return rgb(
        math.floor(255 * math.min(1, pct / 50)),
        math.floor(255 * math.min(1, (100 - pct) / 50)),
        0,
        text
    )
end

function fetch()
  return {
    columns = {
      art.out,
      {
        color.bright_white(user.name .. "@" .. host.name),
        color.bright_red("os:     ") .. os.name,
        color.bright_yellow("kernel: ") .. kernel.sysname .. " " .. kernel.release,
        color.bright_green("cpu:    ") .. cpu.name,
        color.bright_cyan("ram:    ") .. heat_color(memory.percent, string.format("%.1fGB/%.1fGB (%.1f%%)", memory.used_gb, memory.total_gb, memory.percent)),
        color.bright_magenta("uptime: ") .. uptime.pretty,
        color.bright_blue("wm:     ") .. wm.name,
      }
  }
}
end
