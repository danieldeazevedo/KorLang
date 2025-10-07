# 📦 Como Distribuir KorLang - Guia Completo

---

## 🚀 Passo a Passo Completo

### 1️⃣ Preparar Arquivos (5 minutos)

```bash
# Estrutura necessária:
korlang/
├── korlang.c          # Seu interpretador
├── build-release.sh   # Script de build (artifact anterior)
└── README.md          # Descrição do projeto
```

### 2️⃣ Executar Build (2 minutos)

```bash
# Dar permissão
chmod +x build-release.sh

# Executar
./build-release.sh
```

**Resultado:**
```
build/
├── korlang-v3.0-linux-x64.tar.gz      ← Download Linux
├── korlang-v3.0-windows-x64.zip       ← Download Windows
└── korlang-v3.0/
    ├── bin/
    │   ├── korlang                    ← Executável Linux
    │   └── korlang.exe                ← Executável Windows
    ├── src/
    │   └── korlang.c
    ├── examples/
    │   ├── hello.kor
    │   ├── calculator.kor
    │   └── loops.kor
    ├── install.sh                     ← Instalador Linux/Mac
    ├── install.bat                    ← Instalador Windows
    └── README.md
```

### 3️⃣ Testar Localmente (2 minutos)

```bash
# Testar o binário
./build/korlang-v3.0/bin/korlang build/korlang-v3.0/examples/hello.kor

# Testar instalador
cd build/korlang-v3.0/
sudo ./install.sh
korlang examples/calculator.kor
```

---

## 🌐 Opções de Distribuição

### Opção A: GitHub Releases (Recomendado ⭐)

#### 1. Criar Repositório

```bash
# Inicializar git
git init
git add korlang.c build-release.sh README.md
git commit -m "Initial commit - KorLang v3.0"

# Criar repositório no GitHub (github.com/new)
# Depois:
git remote add origin https://github.com/SEU-USUARIO/korlang.git
git branch -M main
git push -u origin main
```

#### 2. Criar Tag de Versão

```bash
git tag -a v3.0.0 -m "KorLang v3.0.0 - Stable Release"
git push origin v3.0.0
```

#### 3. Criar Release no GitHub

1. Acesse: `https://github.com/SEU-USUARIO/korlang/releases/new`

2. Preencha:
   - **Tag**: `v3.0.0`
   - **Title**: `KorLang v3.0.0 - First Stable Release`
   - **Description**:

```markdown
## 🎉 KorLang v3.0.0

Primeira versão estável da linguagem KorLang!

### ✨ Features

- ✅ Variáveis mutáveis e constantes (let, var, const)
- ✅ Funções com recursão e parâmetros
- ✅ Estruturas de controle (if/else, while)
- ✅ Arrays e tipos de dados
- ✅ Operadores aritméticos (+, -, *, /, %)
- ✅ Operadores de comparação (==, !=, <, >, <=, >=)
- ✅ Operadores lógicos (and, or, not)

### 📥 Instalação

#### Linux
```bash
wget https://github.com/SEU-USUARIO/korlang/releases/download/v3.0.0/korlang-v3.0.0-linux-x64.tar.gz
tar -xzf korlang-v3.0.0-linux-x64.tar.gz
cd korlang-v3.0.0
sudo ./install.sh
```

#### Windows
1. Baixe `korlang-v3.0.0-windows-x64.zip`
2. Extraia o arquivo
3. Execute `install.bat` como Administrador

#### macOS
```bash
curl -L https://github.com/SEU-USUARIO/korlang/releases/download/v3.0.0/korlang-v3.0.0-macos.tar.gz -o korlang.tar.gz
tar -xzf korlang.tar.gz
cd korlang-v3.0.0
sudo ./install.sh
```

### 🎓 Uso Básico

```ruby
# hello.kor
let nome = "KorLang"
puts nome

def somar(a, b)
    return a + b
end

puts somar(10, 20)
```

Execute:
```bash
korlang hello.kor
```

### 📚 Documentação

Documentação completa disponível em: [docs/README.md](docs/README.md)

### 🐛 Bugs Conhecidos

Nenhum no momento.

### 📝 Changelog

- Initial release
- Implementação completa de variáveis
- Suporte a funções recursivas
- Loops while funcionais
- Arrays básicos
```

3. **Arrastar arquivos para a área de assets:**
   - `korlang-v3.0.0-linux-x64.tar.gz`
   - `korlang-v3.0.0-windows-x64.zip`
   - `korlang-v3.0.0-macos.tar.gz` (se tiver)

4. Clicar em **"Publish release"**

#### 4. Compartilhar Links

Agora as pessoas podem baixar diretamente:

```
https://github.com/SEU-USUARIO/korlang/releases/download/v3.0.0/korlang-v3.0.0-linux-x64.tar.gz
https://github.com/SEU-USUARIO/korlang/releases/download/v3.0.0/korlang-v3.0.0-windows-x64.zip
```

---

### Opção B: Site Próprio com Netlify/Vercel (Grátis)

#### 1. Criar Site Simples

```html
<!-- index.html -->
<!DOCTYPE html>
<html lang="pt-BR">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>KorLang - Download</title>
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body {
            font-family: 'Segoe UI', system-ui, sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            color: white;
            min-height: 100vh;
            display: flex;
            justify-content: center;
            align-items: center;
            padding: 20px;
        }
        .container {
            max-width: 800px;
            background: rgba(255, 255, 255, 0.1);
            backdrop-filter: blur(10px);
            padding: 40px;
            border-radius: 20px;
            box-shadow: 0 8px 32px rgba(0, 0, 0, 0.3);
        }
        h1 {
            font-size: 3em;
            margin-bottom: 10px;
            text-align: center;
        }
        .subtitle {
            text-align: center;
            opacity: 0.9;
            margin-bottom: 40px;
        }
        .downloads {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(200px, 1fr));
            gap: 20px;
            margin: 30px 0;
        }
        .download-btn {
            background: white;
            color: #667eea;
            padding: 20px;
            border-radius: 10px;
            text-decoration: none;
            text-align: center;
            font-weight: bold;
            transition: transform 0.2s;
            display: block;
        }
        .download-btn:hover {
            transform: translateY(-5px);
            box-shadow: 0 10px 20px rgba(0, 0, 0, 0.2);
        }
        .icon { font-size: 2em; margin-bottom: 10px; }
        .features {
            margin-top: 40px;
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(150px, 1fr));
            gap: 15px;
        }
        .feature {
            background: rgba(255, 255, 255, 0.1);
            padding: 15px;
            border-radius: 10px;
            text-align: center;
        }
        code {
            background: rgba(0, 0, 0, 0.3);
            padding: 15px;
            border-radius: 5px;
            display: block;
            margin: 20px 0;
            font-family: 'Courier New', monospace;
        }
    </style>
</head>
<body>
    <div class="container">
        <h1>🚀 KorLang</h1>
        <p class="subtitle">Linguagem de programação interpretada v3.0</p>

        <div class="downloads">
            <a href="releases/korlang-v3.0.0-linux-x64.tar.gz" class="download-btn">
                <div class="icon">🐧</div>
                <div>Linux x64</div>
                <small>450 KB</small>
            </a>

            <a href="releases/korlang-v3.0.0-windows-x64.zip" class="download-btn">
                <div class="icon">🪟</div>
                <div>Windows x64</div>
                <small>500 KB</small>
            </a>

            <a href="releases/korlang-v3.0.0-macos.tar.gz" class="download-btn">
                <div class="icon">🍎</div>
                <div>macOS</div>
                <small>480 KB</small>
            </a>
        </div>

        <h3>📦 Instalação Rápida</h3>
        <code>curl -L korlang.dev/install.sh | sudo bash</code>

        <h3>✨ Features</h3>
        <div class="features">
            <div class="feature">✅ Variáveis</div>
            <div class="feature">✅ Funções</div>
            <div class="feature">✅ If/Else</div>
            <div class="feature">✅ Loops</div>
            <div class="feature">✅ Arrays</div>
            <div class="feature">✅ Recursão</div>
        </div>

        <h3>🎓 Exemplo</h3>
        <code>let x = 10<br>puts x<br><br>def somar(a, b)<br>    return a + b<br>end<br><br>puts somar(5, 3)</code>

        <p style="text-align: center; margin-top: 30px; opacity: 0.7;">
            <a href="https://github.com/seu-usuario/korlang" style="color: white;">GitHub</a> • 
            <a href="docs.html" style="color: white;">Documentação</a> • 
            <a href="https://discord.gg/korlang" style="color: white;">Discord</a>
        </p>
    </div>
</body>
</html>
```

#### 2. Deploy no Netlify (2 minutos)

```bash
# Estrutura:
site/
├── index.html
└── releases/
    ├── korlang-v3.0.0-linux-x64.tar.gz
    └── korlang-v3.0.0-windows-x64.zip

# Deploy:
# 1. Ir em netlify.com
# 2. Arrastar pasta "site/"
# 3. Pronto! URL: https://seu-projeto.netlify.app
```

---

### Opção C: Script de Instalação Online

Crie um instalador que baixa automaticamente:

```bash
# install.sh (hospedar no GitHub ou site)
#!/bin/bash

VERSION="3.0.0"
BASE_URL="https://github.com/SEU-USUARIO/korlang/releases/download/v$VERSION"

echo "🚀 Instalando KorLang v$VERSION..."

# Detectar sistema
OS=$(uname -s | tr '[:upper:]' '[:lower:]')

if [ "$OS" = "linux" ]; then
    FILE="korlang-v$VERSION-linux-x64.tar.gz"
elif [ "$OS" = "darwin" ]; then
    FILE="korlang-v$VERSION-macos.tar.gz"
else
    echo "❌ Sistema não suportado: $OS"
    exit 1
fi

# Baixar
echo "📥 Baixando $FILE..."
curl -L "$BASE_URL/$FILE" -o "/tmp/$FILE"

# Extrair
echo "📦 Extraindo..."
cd /tmp
tar -xzf "$FILE"

# Instalar
echo "🔧 Instalando..."
cd "korlang-v$VERSION"
sudo ./install.sh

# Limpar
cd /tmp
rm -rf "$FILE" "korlang-v$VERSION"

echo "✅ KorLang instalado com sucesso!"
echo "   Use: korlang arquivo.kor"
```

**Usuários podem instalar com:**
```bash
curl -L https://korlang.dev/install.sh | sudo bash
```

---

### Opção D: Package Managers

#### Snap (Linux)

```yaml
# snapcraft.yaml
name: korlang
version: '3.0.0'
summary: KorLang interpreter
description: |
  Linguagem de programação interpretada focada em simplicidade

base: core20
confinement: strict
grade: stable

apps:
  korlang:
    command: bin/korlang

parts:
  korlang:
    plugin: make
    source: .
    build-packages:
      - gcc
    override-build: |
      gcc -o bin/korlang korlang.c -Wall -O3
      mkdir -p $SNAPCRAFT_PART_INSTALL/bin
      cp bin/korlang $SNAPCRAFT_PART_INSTALL/bin/
```

**Instalar:**
```bash
sudo snap install korlang
```

#### Homebrew (macOS)

```ruby
# korlang.rb
class Korlang < Formula
  desc "Programming language interpreter"
  homepage "https://korlang.dev"
  url "https://github.com/seu-usuario/korlang/archive/v3.0.0.tar.gz"
  sha256 "SHA256_DO_ARQUIVO"

  def install
    system "gcc", "-o", "korlang", "korlang.c", "-O3"
    bin.install "korlang"
  end

  test do
    system "#{bin}/korlang", "--version"
  end
end
```

**Instalar:**
```bash
brew install seu-usuario/tap/korlang
```

---

## 📊 Comparação das Opções

| Método | Facilidade | Alcance | Custo | Recomendado |
|--------|-----------|---------|-------|-------------|
| GitHub Releases | ⭐⭐⭐⭐⭐ | Alto | Grátis | ✅ Sim |
| Site Próprio | ⭐⭐⭐⭐ | Médio | Grátis | ✅ Sim |
| Script Online | ⭐⭐⭐⭐⭐ | Alto | Grátis | ✅ Sim |
| Snap | ⭐⭐⭐ | Alto (Linux) | Grátis | Opcional |
| Homebrew | ⭐⭐ | Médio (Mac) | Grátis | Opcional |

---

## 🎯 Recomendação Final

### Para Iniciantes: Use GitHub Releases + Script Online

```bash
# 1. Build
./build-release.sh

# 2. Subir para GitHub
git add .
git commit -m "Release v3.0.0"
git tag v3.0.0
git push origin main --tags

# 3. Criar release no GitHub com os arquivos
# 4. Criar script install.sh apontando para o GitHub

# 5. Divulgar:
curl -L https://raw.githubusercontent.com/seu-usuario/korlang/main/install.sh | sudo bash
```

---

## 📣 Divulgação

### Onde divulgar:

1. **Reddit**
   - r/programming
   - r/ProgrammingLanguages
   - r/opensource

2. **Dev.to**
   ```markdown
   ---
   title: "Criando minha própria linguagem de programação"
   published: true
   tags: programming, language, compiler, opensource
   ---

   Criei o KorLang, uma linguagem interpretada em C...
   ```

3. **Hacker News**
   - news.ycombinator.com/submit

4. **Discord/Telegram**
   - Grupos de programação

5. **Twitter/X**
   ```
   🚀 Acabei de lançar o KorLang v3.0!

   Uma linguagem de programação interpretada em C
   com sintaxe Ruby/Java.

   ✅ Variáveis, funções, loops
   ✅ Open source
   ✅ Fácil de instalar

   GitHub: github.com/user/korlang
   Download: korlang.dev

   #programming #opensource
   ```

---

## ✅ Checklist Final

Antes de lançar, verifique:

- [ ] Código compila sem erros
- [ ] Exemplos funcionam corretamente
- [ ] README.md completo e claro
- [ ] LICENSE.txt incluído (MIT recomendado)
- [ ] Scripts install.sh e install.bat testados
- [ ] Binários para Linux, Windows, macOS (se possível)
- [ ] Releases criadas no GitHub
- [ ] Site/landing page (opcional mas recomendado)
- [ ] Documentação completa
- [ ] Exemplos de código incluídos

---

## 🎉 Resultado Final

Depois de seguir este guia, você terá:

✅ **Binários compilados** para múltiplas plataformas
✅ **Instaladores automáticos** (install.sh/bat)
✅ **Releases no GitHub** com downloads diretos
✅ **Site de download** (opcional)
✅ **Script de instalação online**
✅ **Documentação completa**
✅ **Exemplos prontos para usar**

**Usuários poderão instalar com:**

```bash
# Opção 1: Script online
curl -L korlang.dev/install.sh | sudo bash

# Opção 2: Download manual
wget https://github.com/user/korlang/releases/latest/download/korlang-linux-x64.tar.gz
tar -xzf korlang-linux-x64.tar.gz
sudo ./install.sh

# Opção 3: Package manager (futuro)
sudo snap install korlang
brew install korlang
```

---

🚀 **Seu interpretador está pronto para o mundo!**

**Próximos passos:**
1. Execute `./build-release.sh`
2. Suba para GitHub
3. Crie release
4. Compartilhe!

Boa sorte com o KorLang! 🎉