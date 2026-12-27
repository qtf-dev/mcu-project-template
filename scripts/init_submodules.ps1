#requires -Version 5.1
<#
.SYNOPSIS
    一键拉取 MCU 模板工程所依赖的四大基础组件（Git Submodule）。
.DESCRIPTION
    将 embedded-time、embedded-ring-buffer、embedded-logger、embedded-coro
    分别挂载至 components/utilities/ 与 middlewares/ 标准路径下。
.PARAMETER UseHttps
    指定此开关时改用 HTTPS 协议克隆（默认使用 SSH）。
#>
param(
    [switch]$UseHttps
)

$ErrorActionPreference = "Stop"

$repoRoot = Split-Path -Parent $PSScriptRoot
Push-Location $repoRoot

try
{
    if (-not (Test-Path (Join-Path $repoRoot ".git")))
    {
        Write-Host "[INFO] 当前目录尚无 .git，正在初始化本地 Git 仓库..." -ForegroundColor Yellow
        git init -b main
        if ($LASTEXITCODE -ne 0)
        {
            throw "git init 失败"
        }
    }

    $prefix = if ($UseHttps)
    {
        "https://github.com/qtf-dev/"
    }
    else
    {
        "git@github.com:qtf-dev/"
    }

    $submodules = @(
        @{ Name = "embedded-time";        Path = "components/utilities/time" },
        @{ Name = "embedded-ring-buffer"; Path = "components/utilities/ring_buffer" },
        @{ Name = "embedded-logger";      Path = "components/utilities/logger" },
        @{ Name = "embedded-coro";        Path = "middlewares/coro" }
    )

    foreach ($mod in $submodules)
    {
        $url = "$prefix$($mod.Name).git"
        $dst = $mod.Path

        if (Test-Path (Join-Path $repoRoot $dst))
        {
            Write-Host "[SKIP] 目录已存在：$dst" -ForegroundColor DarkYellow
            continue
        }

        Write-Host "[ADD ] $($mod.Name) -> $dst" -ForegroundColor Cyan
        git submodule add $url $dst
        if ($LASTEXITCODE -ne 0)
        {
            throw "添加子模块失败：$url"
        }
    }

    Write-Host "[SYNC] 更新所有子模块..." -ForegroundColor Cyan
    git submodule update --init --recursive
    if ($LASTEXITCODE -ne 0)
    {
        throw "子模块更新失败"
    }

    Write-Host "[DONE] 四大基础组件挂载完成，可直接打开 project/mdk/mcu_template.uvprojx。" -ForegroundColor Green
}
finally
{
    Pop-Location
}
