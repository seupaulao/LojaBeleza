# Passos para Compilar o Projeto — Loja de Produtos de Beleza

## Ambiente

- Sistema Operacional: Ubuntu/Debian (Linux)
- Compilador C++: `g++` (suporte a C++17)
- Compilador C: `gcc` (para o SQLite3 amalgamation)
- Ferramenta de download: `curl`

---

## Problema: `libsqlite3-dev` não disponível

O cabeçalho `sqlite3.h` necessário para compilar não estava instalado no sistema.  
O pacote `libsqlite3-dev` exige privilégios de administrador (`sudo`), que não estavam disponíveis.

**Solução adotada:** usar a **amalgamação oficial do SQLite3** — distribuição de arquivo único  
(`sqlite3.h` + `sqlite3.c`) que pode ser incluída diretamente no projeto, sem instalação.

---

## Passo 1 — Baixar a Amalgamação do SQLite3

```bash
curl -sL https://www.sqlite.org/2024/sqlite-amalgamation-3450100.zip -o sqlite-amal.zip
```

Extrair apenas os dois arquivos necessários:

```bash
unzip -j sqlite-amal.zip "*/sqlite3.h" "*/sqlite3.c" -d .
```

Remover o arquivo zip:

```bash
rm sqlite-amal.zip
```

Após este passo, os arquivos `sqlite3.h` e `sqlite3.c` estarão na raiz do projeto.

---

## Passo 2 — Ajustar o include de `sqlite3.h`

Como o `sqlite3.h` está no próprio diretório do projeto (e não no sistema),  
o include nos arquivos `.h` e `.cpp` deve usar **aspas duplas**, não chevrons:

```cpp
// Errado (busca no sistema):
#include <sqlite3.h>

// Correto (busca no diretório local):
#include "sqlite3.h"
```

Arquivos que contêm este include:
- `Database.h`
- `Database.cpp`
- `Fornecedor.cpp`
- `Cliente.cpp`
- `Item.cpp`
- `Venda.cpp`

---

## Passo 3 — Compilar o SQLite3 como C (separado)

O `sqlite3.c` **deve ser compilado como C**, não C++.  
Compilar junto com os arquivos `.cpp` usando `g++` gera erros de conversão de ponteiros.

```bash
gcc -c sqlite3.c -o sqlite3.o
```

Este comando gera o arquivo objeto `sqlite3.o`.

---

## Passo 4 — Compilar e linkar o projeto

```bash
g++ -std=c++17 -o loja \
    main.cpp \
    Database.cpp \
    Fornecedor.cpp \
    Cliente.cpp \
    Item.cpp \
    VendaItem.cpp \
    Venda.cpp \
    Caixa.cpp \
    Menu.cpp \
    sqlite3.o \
    -lpthread -ldl
```

- `-std=c++17` — padrão C++17 (necessário para `std::all_of` e outras features)
- `sqlite3.o` — objeto pré-compilado do SQLite3
- `-lpthread` — threads POSIX (dependência interna do SQLite3)
- `-ldl` — dynamic linking (dependência interna do SQLite3)

---

## Resultado

O executável `loja` é gerado no diretório do projeto.

```bash
./loja
```

O arquivo `loja.db` é criado automaticamente na primeira execução com todas as tabelas necessárias.

---

## Resumo dos arquivos de suporte ao SQLite3

| Arquivo     | Origem                                    | Função                              |
|-------------|-------------------------------------------|-------------------------------------|
| `sqlite3.h` | SQLite amalgamation 3.45.1                | Cabeçalho da API do SQLite3         |
| `sqlite3.c` | SQLite amalgamation 3.45.1                | Implementação completa do SQLite3   |
| `sqlite3.o` | Gerado por `gcc -c sqlite3.c -o sqlite3.o`| Objeto linkado ao executável final  |
