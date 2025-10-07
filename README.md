# 📚 KorLang - Documentação Completa v3.0

> Linguagem de programação interpretada em C, com sintaxe Java/Ruby, focada em desenvolvimento web e bots Discord

---

## 📑 Índice

1. [Instalação](#instalacao)
2. [Variáveis](#variaveis)
3. [Tipos de Dados](#tipos)
4. [Operadores](#operadores)
5. [Estruturas de Controle](#controle)
6. [Funções](#funcoes)
7. [Arrays](#arrays)
8. [Entrada/Saída](#io)
9. [Exemplos Completos](#exemplos)
10. [Referência Rápida](#referencia)

---

<a name="instalacao"></a>
## 🚀 1. Instalação

### No Replit

```bash
# 1. Criar arquivo korlang.c (copiar código do interpretador)

# 2. Compilar
gcc -o korlang korlang.c

# 3. Executar
./korlang programa.kor
```

### Local (Linux/Mac)

```bash
# Compilar
gcc -o korlang korlang.c -Wall

# Executar
./korlang arquivo.kor
```

### Windows

```bash
# Compilar com MinGW/GCC
gcc -o korlang.exe korlang.c

# Executar
korlang.exe arquivo.kor
```

---

<a name="variaveis"></a>
## 📦 2. Variáveis

### Declaração

```ruby
# Variáveis mutáveis
let nome = "João"
var idade = 25

# Constantes (não podem ser alteradas)
const PI = 3.14159
const VERSAO = "1.0.0"
```

### Reatribuição

```ruby
let x = 10
x = 20        # OK - variável mutável

const Y = 5
Y = 10        # ERRO! - constante não pode mudar
```

### Regras de Nomes

- ✅ Podem conter: letras, números, underscore `_`
- ✅ Devem começar com letra ou `_`
- ❌ Não podem ser palavras reservadas

```ruby
let usuario = "Ana"      # ✅ OK
let _temp = 10           # ✅ OK
let valor123 = 50        # ✅ OK
let 123valor = 50        # ❌ ERRO
let if = 10              # ❌ ERRO (palavra reservada)
```

---

<a name="tipos"></a>
## 🎯 3. Tipos de Dados

### Números (Number)

```ruby
let inteiro = 42
let decimal = 3.14
let negativo = -10
let calculo = 5 + 3.2    # Resultado: 8.2
```

### Strings (Text)

```ruby
let nome = "KorLang"
let mensagem = "Olá, mundo!"
let vazio = ""
```

### Booleanos (Boolean)

```ruby
let ativo = true
let desligado = false

let maior = 10 > 5       # true
let igual = 5 == 5       # true
```

### Nil (Nulo)

```ruby
let vazio = nil
let indefinido = nil
```

### Arrays (Listas)

```ruby
let numeros = [1, 2, 3, 4, 5]
let nomes = ["Ana", "João", "Maria"]
let misturado = [1, "texto", true, 3.14]
let vazio = []
```

---

<a name="operadores"></a>
## ⚙️ 4. Operadores

### Aritméticos

```ruby
let soma = 10 + 5        # 15
let subtracao = 10 - 5   # 5
let multiplicacao = 10 * 5  # 50
let divisao = 10 / 5     # 2
let modulo = 10 % 3      # 1 (resto da divisão)

# Precedência
let resultado = 2 + 3 * 4      # 14 (não 20)
let correto = (2 + 3) * 4      # 20
```

### Comparação

```ruby
let igual = 5 == 5           # true
let diferente = 5 != 3       # true
let maior = 10 > 5           # true
let menor = 5 < 10           # true
let maior_igual = 10 >= 10   # true
let menor_igual = 5 <= 10    # true
```

### Lógicos

```ruby
let e = true and false       # false
let ou = true or false       # true
let nao = not true           # false

# Exemplos práticos
let pode_entrar = idade >= 18 and tem_ingresso
let tem_desconto = is_estudante or is_idoso
```

### Atribuição

```ruby
let x = 10           # Atribuição simples
x = x + 5            # Atualização (x agora é 15)
```

---

<a name="controle"></a>
## 🔀 5. Estruturas de Controle

### If / Else (Condicional)

```ruby
# If simples
if idade >= 18
    puts "Maior de idade"
end

# If com else
if temperatura > 25
    puts "Está quente"
else
    puts "Está frio"
end

# If aninhado
if nota >= 7
    puts "Aprovado!"
else
    if nota >= 5
        puts "Recuperação"
    else
        puts "Reprovado"
    end
end

# Com comparações
let numero = 15

if numero > 10 and numero < 20
    puts "Número entre 10 e 20"
end
```

### While (Loop)

```ruby
# Loop básico
let contador = 0

while contador < 5
    puts contador
    contador = contador + 1
end
# Imprime: 0, 1, 2, 3, 4

# Loop com condição
let senha = 0

while senha != 1234
    puts "Senha incorreta"
    senha = 1234  # (em um programa real, pegaria input)
end

# Loop infinito (cuidado!)
while true
    puts "Infinito"
    # Precisa de break (ainda não implementado)
end
```

### For (Loop em Range) - EM DESENVOLVIMENTO

```ruby
# Sintaxe planejada (ainda não funciona totalmente)
for i in 0..10
    puts i
end
```

---

<a name="funcoes"></a>
## 🔧 6. Funções

### Declaração

```ruby
# Função sem parâmetros
def saudar()
    puts "Olá!"
end

# Função com parâmetros
def soma(a, b)
    return a + b
end

# Função com múltiplos parâmetros
def calcular(x, y, z)
    let resultado = x + y * z
    return resultado
end
```

### Chamada de Funções

```ruby
# Chamar função
saudar()                    # Imprime: Olá!

# Função com retorno
let total = soma(10, 20)    # total = 30
puts total

# Passar valores
def multiplicar(a, b)
    return a * b
end

let resultado = multiplicar(5, 3)  # 15
```

### Return (Retorno)

```ruby
def verificar_idade(idade)
    if idade >= 18
        return "Adulto"
    else
        return "Menor"
    end
end

let status = verificar_idade(20)
puts status  # "Adulto"
```

---

<a name="arrays"></a>
## 📊 7. Arrays (Listas)

### Criação

```ruby
# Array vazio
let lista = []

# Array com valores
let numeros = [1, 2, 3, 4, 5]
let frutas = ["Maçã", "Banana", "Laranja"]
let misturado = [1, "texto", true, 3.14]
```

### Operações (Em desenvolvimento)

```ruby
# Acesso a elementos (planejado)
let primeiro = numeros[0]     # 1
let ultimo = numeros[4]       # 5

# Adicionar elementos (planejado)
numeros.push(6)               # [1, 2, 3, 4, 5, 6]

# Tamanho (planejado)
let tamanho = numeros.length  # 6

# Iterar (planejado)
for item in numeros
    puts item
end
```

---

<a name="io"></a>
## 💬 8. Entrada/Saída

### Saída (Print)

```ruby
# puts - imprime com nova linha
puts "Olá, mundo!"
puts 42
puts true

# print - imprime sem nova linha (mesmo comportamento que puts por enquanto)
print "Valor: "
print 100

# Imprimir variáveis
let nome = "Maria"
puts nome

# Imprimir expressões
puts 10 + 20      # 30
puts 5 > 3        # true
```

### Entrada (Input) - EM DESENVOLVIMENTO

```ruby
# Planejado para versões futuras
let nome = input("Digite seu nome: ")
let idade = input_number("Digite sua idade: ")
```

---

<a name="exemplos"></a>
## 📝 9. Exemplos Completos

### Exemplo 1: Hello World

```ruby
# hello.kor
puts "Olá, KorLang!"
```

### Exemplo 2: Calculadora

```ruby
# calculadora.kor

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

let x = 10
let y = 5

puts somar(x, y)         # 15
puts subtrair(x, y)      # 5
puts multiplicar(x, y)   # 50
puts dividir(x, y)       # 2
```

### Exemplo 3: Contagem

```ruby
# contagem.kor

puts "Contando de 1 a 10:"

let i = 1
while i <= 10
    puts i
    i = i + 1
end

puts "Fim!"
```

### Exemplo 4: Verificador de Idade

```ruby
# idade.kor

def classificar_idade(anos)
    if anos < 12
        return "Criança"
    else
        if anos < 18
            return "Adolescente"
        else
            if anos < 60
                return "Adulto"
            else
                return "Idoso"
            end
        end
    end
end

let idade = 25
let classificacao = classificar_idade(idade)

puts "Idade:"
puts idade
puts "Classificação:"
puts classificacao
```

### Exemplo 5: Números Pares

```ruby
# pares.kor

puts "Números pares de 0 a 20:"

let numero = 0
while numero <= 20
    let resto = numero % 2

    if resto == 0
        puts numero
    end

    numero = numero + 1
end
```

### Exemplo 6: Fatorial

```ruby
# fatorial.kor

def fatorial(n)
    if n <= 1
        return 1
    else
        let anterior = fatorial(n - 1)
        return n * anterior
    end
end

puts "Fatorial de 5:"
let resultado = fatorial(5)
puts resultado  # 120
```

### Exemplo 7: Arrays

```ruby
# arrays.kor

let numeros = [10, 20, 30, 40, 50]
puts "Lista de números:"
puts numeros

let frutas = ["Maçã", "Banana", "Laranja"]
puts "Lista de frutas:"
puts frutas

let misturado = [1, "texto", true, 3.14]
puts "Lista mista:"
puts misturado
```

---

<a name="referencia"></a>
## 📖 10. Referência Rápida

### Palavras Reservadas

```
let, var, const          # Variáveis
def, end, return         # Funções
if, else                 # Condicionais
while, for, in           # Loops
puts, print              # Saída
true, false, nil         # Literais
and, or, not             # Lógicos
```

### Tipos de Dados

| Tipo | Exemplo | Descrição |
|------|---------|-----------|
| Number | `42`, `3.14`, `-10` | Números inteiros e decimais |
| String | `"texto"` | Texto entre aspas duplas |
| Boolean | `true`, `false` | Valores lógicos |
| Nil | `nil` | Valor nulo/vazio |
| Array | `[1, 2, 3]` | Lista de valores |

### Operadores

| Categoria | Operadores |
|-----------|------------|
| Aritméticos | `+` `-` `*` `/` `%` |
| Comparação | `==` `!=` `<` `>` `<=` `>=` |
| Lógicos | `and` `or` `not` |
| Atribuição | `=` |

### Estrutura de Programa

```ruby
# 1. Definir constantes
const VERSAO = "1.0"

# 2. Definir funções
def minha_funcao(param)
    # código
    return valor
end

# 3. Código principal
let x = 10

if x > 5
    puts "Maior"
end

while x > 0
    puts x
    x = x - 1
end
```

---

## 🎓 Dicas e Boas Práticas

### 1. Nomenclatura

```ruby
# ✅ BOM
let nomeUsuario = "João"
const TAXA_JUROS = 0.05
def calcularTotal(valor)

# ❌ EVITE
let a = "João"
let x123 = 0.05
def f(v)
```

### 2. Indentação

```ruby
# ✅ BOM
if condicao
    puts "Verdadeiro"
    let x = 10
end

# ❌ EVITE
if condicao
puts "Verdadeiro"
let x = 10
end
```

### 3. Comentários

```ruby
# Comentário de uma linha

# Função que calcula a soma
def somar(a, b)
    return a + b  # Retorna o resultado
end
```

### 4. Constantes

```ruby
# Use MAIÚSCULAS para constantes
const MAX_TENTATIVAS = 3
const URL_API = "https://api.exemplo.com"
```

---

## 🐛 Debugging

### Imprimir Valores

```ruby
let x = 10
puts "Debug: valor de x ="
puts x

let resultado = calcular(5, 3)
puts "Debug: resultado ="
puts resultado
```

### Verificar Condições

```ruby
let idade = 25

puts "Verificando idade..."
puts idade

if idade >= 18
    puts "É maior de idade"
else
    puts "É menor de idade"
end
```

---

## 🚧 Recursos em Desenvolvimento

### Planejados para v4.0

- ✅ Classes e Objetos
- ✅ Módulos e Imports
- ✅ Tratamento de Erros (try/catch)
- ✅ Input de usuário
- ✅ Manipulação de arquivos
- ✅ HTTP requests
- ✅ Discord bot API
- ✅ Strings interpolation
- ✅ Array methods (map, filter, reduce)
- ✅ Hash maps / Dicionários

---

## ⚡ Performance

### Loops Eficientes

```ruby
# ✅ BOM - loop simples
let i = 0
while i < 1000
    i = i + 1
end

# ⚠️ CUIDADO - operações pesadas
let i = 0
while i < 1000000
    let x = calcular_complexo(i)
    i = i + 1
end
```

---

## 📚 Recursos Adicionais

### Comunidade

- GitHub: (em breve)
- Discord: (em breve)
- Docs: Esta documentação

### Tutoriais

1. **Iniciante**: Variáveis e operadores
2. **Intermediário**: Funções e arrays
3. **Avançado**: Web APIs e bots

### Exemplos de Projetos

- 🤖 Bot Discord
- 🌐 API REST
- 🎮 Jogo de adivinhação
- 📊 Sistema de notas
- 💰 Calculadora financeira

---

## 📄 Licença

KorLang v3.0 - Open Source
Criado para aprendizado e desenvolvimento web

---

## 🎉 Começe Agora!

```ruby
# seu_primeiro_programa.kor

puts "Bem-vindo ao KorLang!"

let nome = "Programador"
puts nome

def saudar(nome)
    puts "Olá,"
    puts nome
    return true
end

saudar("Mundo")

puts "KorLang está pronto para usar! 🚀"
```

**Compile e execute:**
```bash
gcc -o korlang korlang.c
./korlang seu_primeiro_programa.kor
```

---

✨ **Happy Coding com KorLang!** ✨