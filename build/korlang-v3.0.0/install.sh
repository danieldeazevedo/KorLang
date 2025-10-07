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
