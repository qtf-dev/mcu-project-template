#requires -Version 5.1
<#
.SYNOPSIS
    从指定工程模板一键派生新的 MCU 工程目录。
.DESCRIPTION
    将 templates/<Template> 复制到目标目录，按工程名重命名工程文件（如 .uvprojx），
    并可选自动初始化 Git 仓库与拉取四大基础组件 Submodule。
.PARAMETER Template
    模板名称（对应 templates/ 下的子目录名），默认 keil-mdk。
.PARAMETER Name
    新工程名称（用于生成目录名与工程文件名，例如 lcr_meter）。
.PARAMETER Dest
    目标父目录路径，默认当前工作目录。
.PARAMETER InitSubmodules
    是否自动执行模板内置的 scripts/init_submodules.ps1 拉取子模块。
.PARAMETER UseHttps
    与 -InitSubmodules 配合使用，改为 HTTPS 协议克隆子模块。
#>
param(
    [string]$Template = "keil-mdk",
    [Parameter(Mandatory = $true)]
    [string]$Name,
    [string]$Dest = (Get-Location).Path,
    [switch]$InitSubmodules,
    [switch]$UseHttps
)

$ErrorActionPreference = "Stop"

$repoRoot = Split-Path -Parent $PSScriptRoot
$srcDir = Join-Path (Join-Path $repoRoot "templates") $Template
if (-not (Test-Path -LiteralPath $srcDir))
{
    $available = (Get-ChildItem -LiteralPath (Join-Path $repoRoot "templates") -Directory | Select-Object -ExpandProperty Name) -join ", "
    throw "未找到模板 '$Template'。当前可用模板：$available"
}

$targetDir = Join-Path $Dest $Name
if (Test-Path -LiteralPath $targetDir)
{
    throw "目标目录已存在：$targetDir"
}

Write-Host "[COPY] $Template -> $targetDir" -ForegroundColor Cyan
Copy-Item -LiteralPath $srcDir -Destination $targetDir -Recurse -Force

# 若为 Keil MDK 模板，按新工程名重命名 .uvprojx 并更新 OutputName / LayName
$uvprojx = Join-Path $targetDir "project\mdk\mcu_template.uvprojx"
if (Test-Path -LiteralPath $uvprojx)
{
    $newUvprojx = Join-Path $targetDir ("project\mdk\{0}.uvprojx" -f $Name)
    $content = Get-Content -LiteralPath $uvprojx -Raw -Encoding UTF8
    $content = $content.Replace("<OutputName>mcu_template</OutputName>", "<OutputName>$Name</OutputName>")
    $content = $content.Replace("<LayName>mcu_template</LayName>", "<LayName>$Name</LayName>")
    [System.IO.File]::WriteAllText($newUvprojx, $content, (New-Object System.Text.UTF8Encoding($false)))
    Remove-Item -LiteralPath $uvprojx -Force
    Write-Host "[REN ] mcu_template.uvprojx -> $Name.uvprojx" -ForegroundColor Cyan
}

if ($InitSubmodules)
{
    $initScript = Join-Path $targetDir "scripts\init_submodules.ps1"
    if (Test-Path -LiteralPath $initScript)
    {
        if ($UseHttps)
        {
            & $initScript -UseHttps
        }
        else
        {
            & $initScript
        }
    }
}

Write-Host "[DONE] 新工程已创建：$targetDir" -ForegroundColor Green
