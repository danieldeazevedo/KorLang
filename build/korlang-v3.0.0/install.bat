@echo off
setlocal

set VERSION=3.0.0
set INSTALL_DIR=%ProgramFiles%\KorLang
set BINARY=bin\korlang.exe

echo ╔════════════════════════════════════╗
echo ║   KorLang v%VERSION% Installer    ║
echo ╚════════════════════════════════════╝
echo.

REM Verificar admin
net session >nul 2>&1
if %errorLevel% neq 0 (
    echo ❌ Execute como Administrador!
    echo    Clique com botão direito ^> "Executar como administrador"
    pause
    exit /b 1
)

REM Verificar se binário existe
if not exist "%BINARY%" (
    echo ❌ korlang.exe não encontrado em bin\
    pause
    exit /b 1
)

REM Criar diretório
echo 📦 Instalando em %INSTALL_DIR%...
if not exist "%INSTALL_DIR%" mkdir "%INSTALL_DIR%"

REM Copiar binário
copy /Y "%BINARY%" "%INSTALL_DIR%\"
echo ✅ KorLang copiado!

REM Adicionar ao PATH
echo 📌 Adicionando ao PATH...
setx /M PATH "%PATH%;%INSTALL_DIR%" >nul 2>&1

if %errorLevel% equ 0 (
    echo ✅ PATH atualizado!
    echo.
    echo 🚀 Abra um NOVO terminal e use:
    echo    korlang arquivo.kor
) else (
    echo ⚠️  Adicione manualmente ao PATH:
    echo    %INSTALL_DIR%
)

echo.
pause
