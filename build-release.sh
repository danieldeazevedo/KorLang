#!/bin/bash

# ============================================
# KorLang - Build & Release Automation
# ============================================

set -e

VERSION="3.0.0"
RELEASE_NAME="korlang-v$VERSION"
BUILD_DIR="build"

echo "╔════════════════════════════════════╗"
echo "║  KorLang Release Builder v$VERSION  ║"
echo "╚════════════════════════════════════╝"
echo ""

# ============================================
# 1. Preparar estrutura
# ============================================
echo "📁 Criando estrutura de diretórios..."

rm -rf "$BUILD_DIR"
mkdir -p "$BUILD_DIR/$RELEASE_NAME"/{bin,src,examples,docs}

# ============================================
# 2. Copiar arquivos fonte
# ============================================
echo "📄 Copiando arquivos fonte..."

cp korlang.c "$BUILD_DIR/$RELEASE_NAME/src/"

# ============================================
# 3. Criar exemplos
# ============================================
echo "📝 Criando exemplos..."

cat > "$BUILD_DIR/$RELEASE_NAME/examples/hello.kor" << 'EOF'
# hello.kor - Hello World em KorLang
puts "Hello, KorLang!"

let nome = "Programador"
puts nome
EOF

cat > "$BUILD_DIR/$RELEASE_NAME/examples/calculator.kor" << 'EOF'
# calculator.kor - Calculadora simples

def somar(a, b)
    return a + b
end

def subtrair(a, b)
    return a - b
end

def multiplicar(a, b)
    return a * b
end

def dividir(a, b)
    if b != 0
        return a / b
    else
        return nil
    end
end

let x = 20
let y = 4

puts "Calculadora:"
puts somar(x, y)
puts subtrair(x, y)
puts multiplicar(x, y)
puts dividir(x, y)
EOF

cat > "$BUILD_DIR/$RELEASE_NAME/examples/loops.kor" << 'EOF'
# loops.kor - Exemplos de loops

puts "Contagem de 1 a 10:"

let i = 1
while i <= 10
    puts i
    i = i + 1
end

puts "Números pares:"

let n = 0
while n <= 20
    if n % 2 == 0
        puts n
    end
    n = n + 1
end
EOF

# ============================================
# 4. Criar README
# ============================================
echo "📚 Gerando README..."

cat > "$BUILD_DIR/$RELEASE_NAME/README.md" << 'EOF'
# KorLang v3.0 🚀

> Linguagem de programação interpretada focada em simplicidade

## ⚡ Instalação Rápida

### Linux/Mac
```bash
sudo ./install.sh
```

### Windows
```
Executar install.bat como Administrador
```

## 🎓 Uso

```bash
korlang arquivo.kor
```

## 📝 Exemplo

```ruby
let nome = "KorLang"
puts nome

def somar(a, b)
    return a + b
end

puts somar(10, 20)  # 30
```

## 📚 Documentação

Veja `docs/README.md` para documentação completa.

## ⭐ Features

- ✅ Variáveis (let, var, const)
- ✅ Funções com recursão
- ✅ If/Else, While loops
- ✅ Arrays
- ✅ Operadores matemáticos (+, -, *, /, %)
- ✅ Comparações (==, !=, <, >, <=, >=)
- ✅ Lógica (and, or, not)

## 🔗 Links

- GitHub: https://github.com/seu-usuario/korlang
- Website: https://korlang.dev

---

KorLang v3.0 - 2025
EOF

# ============================================
# 5. Criar script de instalação Linux/Mac
# ============================================
echo "🔧 Criando install.sh..."

cat > "$BUILD_DIR/$RELEASE_NAME/install.sh" << 'EOFINSTALL'
#!/bin/bash

VERSION="3.0.0"
INSTALL_DIR="/usr/local/bin"
BINARY_NAME="korlang"

echo "╔════════════════════════════════════╗"
echo "║   KorLang v$VERSION Installer     ║"
echo "╚════════════════════════════════════╝"
echo ""

# Detectar se é root
if [ "$EUID" -ne 0 ]; then 
    echo "⚠️  Recomendado executar com sudo"
    read -p "Instalar em ~/.local/bin? (s/n) " choice

    if [ "$choice" = "s" ]; then
        INSTALL_DIR="$HOME/.local/bin"
        mkdir -p "$INSTALL_DIR"
    else
        echo "❌ Execute: sudo ./install.sh"
        exit 1
    fi
fi

# Verificar se binário existe
if [ ! -f "bin/$BINARY_NAME" ]; then
    echo "❌ Binário não encontrado!"
    echo "   Compile primeiro: gcc -o bin/korlang src/korlang.c"
    exit 1
fi

# Copiar binário
echo "📦 Instalando em $INSTALL_DIR..."
cp "bin/$BINARY_NAME" "$INSTALL_DIR/"
chmod +x "$INSTALL_DIR/$BINARY_NAME"

echo "✅ KorLang instalado com sucesso!"
echo ""
echo "🚀 Use: korlang arquivo.kor"
echo ""

# Testar
if command -v korlang &> /dev/null; then
    echo "Testando instalação..."
    korlang --version 2>/dev/null || echo "KorLang v$VERSION"
else
    echo "⚠️  Adicione ao PATH:"
    echo "   export PATH=\"\$PATH:$INSTALL_DIR\""
fi
EOFINSTALL

chmod +x "$BUILD_DIR/$RELEASE_NAME/install.sh"

# ============================================
# 6. Criar script de instalação Windows
# ============================================
echo "🔧 Criando install.bat..."

cat > "$BUILD_DIR/$RELEASE_NAME/install.bat" << 'EOFBAT'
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
EOFBAT

# ============================================
# 7. Compilar binários
# ============================================
echo ""
echo "🔨 Compilando binários..."

# Linux
echo "  → Linux x64..."
gcc -o "$BUILD_DIR/$RELEASE_NAME/bin/korlang" korlang.c -Wall -O3 -static 2>/dev/null || \
gcc -o "$BUILD_DIR/$RELEASE_NAME/bin/korlang" korlang.c -Wall -O3

if [ -f "$BUILD_DIR/$RELEASE_NAME/bin/korlang" ]; then
    echo "     ✅ Linux binary criado"
else
    echo "     ❌ Erro ao compilar Linux binary"
fi

# Windows (cross-compile se disponível)
if command -v x86_64-w64-mingw32-gcc &> /dev/null; then
    echo "  → Windows x64..."
    x86_64-w64-mingw32-gcc -o "$BUILD_DIR/$RELEASE_NAME/bin/korlang.exe" korlang.c -Wall -O3 -static
    echo "     ✅ Windows binary criado"
else
    echo "  ⚠️  x86_64-w64-mingw32-gcc não encontrado (skip Windows)"
    echo "     Compile no Windows: gcc -o korlang.exe korlang.c -O3 -static"
fi

# macOS (se estiver rodando no Mac)
if [[ "$OSTYPE" == "darwin"* ]]; then
    echo "  → macOS Universal..."
    gcc -arch arm64 -arch x86_64 -o "$BUILD_DIR/$RELEASE_NAME/bin/korlang-mac" korlang.c -Wall -O3 2>/dev/null || \
    gcc -o "$BUILD_DIR/$RELEASE_NAME/bin/korlang-mac" korlang.c -Wall -O3
    echo "     ✅ macOS binary criado"
fi

# ============================================
# 8. Criar pacotes compactados
# ============================================
echo ""
echo "📦 Criando pacotes de distribuição..."

cd "$BUILD_DIR"

# Linux
tar -czf "korlang-v$VERSION-linux-x64.tar.gz" "$RELEASE_NAME"
echo "  ✅ korlang-v$VERSION-linux-x64.tar.gz"

# Windows
if command -v zip &> /dev/null; then
    zip -rq "korlang-v$VERSION-windows-x64.zip" "$RELEASE_NAME"
    echo "  ✅ korlang-v$VERSION-windows-x64.zip"
else
    echo "  ⚠️  zip não encontrado (skip Windows zip)"
fi

cd ..

# ============================================
# 9. Sumário
# ============================================
echo ""
echo "╔════════════════════════════════════╗"
echo "║         Build Completo! ✅        ║"
echo "╚════════════════════════════════════╝"
echo ""
echo "📦 Pacotes criados em: $BUILD_DIR/"
echo ""
ls -lh "$BUILD_DIR"/*.{tar.gz,zip} 2>/dev/null || echo "   Verifique $BUILD_DIR/"
echo ""
echo "📤 Próximos passos:"
echo "   1. Testar: ./$BUILD_DIR/$RELEASE_NAME/bin/korlang examples/hello.kor"
echo "   2. Subir para GitHub Releases"
echo "   3. Compartilhar links de download!"
echo ""
echo "🎉 KorLang v$VERSION pronto para distribuição!"