Esse projeto é totalmente viável em C++ com SQLite3 e é um excelente exercício para aprender CRUD, persistência de dados e programação orientada a objetos.

Eu estruturaria a aplicação da seguinte forma.

## Estrutura do projeto

```text
LojaBeleza/
│
├── main.cpp
├── Menu.cpp
├── Menu.h
│
├── Database.cpp
├── Database.h
│
├── Fornecedor.cpp
├── Fornecedor.h
│
├── Cliente.cpp
├── Cliente.h
│
├── Item.cpp
├── Item.h
│
├── Caixa.cpp
├── Caixa.h
│
├── Venda.cpp
├── Venda.h
│
├── VendaItem.cpp
├── VendaItem.h
│
└── loja.db
```

---

# Banco de Dados

```sql
CREATE TABLE fornecedor(

    id INTEGER PRIMARY KEY AUTOINCREMENT,
    nome TEXT NOT NULL,
    telefone TEXT,
    email TEXT
);

CREATE TABLE cliente(

    id INTEGER PRIMARY KEY AUTOINCREMENT,
    nome TEXT NOT NULL,
    telefone TEXT
);

CREATE TABLE item(

    id INTEGER PRIMARY KEY AUTOINCREMENT,
    nome TEXT NOT NULL,
    marca TEXT,
    preco REAL,
    estoque INTEGER,
    fornecedor_id INTEGER,

    FOREIGN KEY(fornecedor_id)
        REFERENCES fornecedor(id)
);

CREATE TABLE venda(

    id INTEGER PRIMARY KEY AUTOINCREMENT,
    data TEXT,
    cliente_id INTEGER,
    total REAL,
    recebido REAL,
    troco REAL,

    FOREIGN KEY(cliente_id)
        REFERENCES cliente(id)
);

CREATE TABLE venda_item(

    id INTEGER PRIMARY KEY AUTOINCREMENT,
    venda_id INTEGER,
    item_id INTEGER,
    quantidade INTEGER,
    preco REAL,
    subtotal REAL,

    FOREIGN KEY(venda_id)
        REFERENCES venda(id),

    FOREIGN KEY(item_id)
        REFERENCES item(id)
);
```

---

# Menu Principal

```text
====================================
     LOJA DE PRODUTOS DE BELEZA
====================================

[A] Cadastro Fornecedor
[B] Cadastro Item
[C] Cadastro Cliente
[D] Caixa

[Q] Sair

Opção:
```

---

# Cadastro Fornecedor

```text
=============================
CADASTRO DE FORNECEDOR
=============================

[A] Novo

[B] Listar

[C] Alterar

[D] Excluir

[V] Voltar
```

---

# Cadastro Cliente

Mesmo padrão.

---

# Cadastro Item

Mesmo padrão.

---

## Novo Item

```text
Nome.............: Shampoo Dove

Marca............: Dove

Preço............: 29.90

Estoque..........: 20

Fornecedor.......: 3
```

---

# Caixa

Tela inicial

```text
==================================
            CAIXA
==================================

Código ou nome do produto
(. Finalizar venda)

Produto:
```

Se digitar

```
1
```

ou

```
Shampoo Dove
```

o sistema encontra.

Depois pergunta

```
Quantidade:
```

Exemplo

```
2
```

Adiciona à venda.

Tabela

```text
--------------------------------------------------------------
COD  PRODUTO                 QTD     UNIT      SUBTOTAL
--------------------------------------------------------------

1    Shampoo Dove             2      29.90      59.80

--------------------------------------------------------------

TOTAL:                                     R$ 59.80
```

O cursor volta para

```
Produto:
```

Novo item

```
Sabonete
```

Quantidade

```
3
```

Tabela

```text
--------------------------------------------------------------
COD  PRODUTO                 QTD     UNIT      SUBTOTAL
--------------------------------------------------------------

1    Shampoo Dove             2      29.90      59.80

4    Sabonete Lux             3       5.90      17.70

--------------------------------------------------------------

TOTAL:                                     R$ 77.50
```

---

## Finalizar

Usuário digita

```
.
```

Sistema

```text
===================================

TOTAL DA VENDA

R$ 77.50

Valor recebido:
```

Cliente paga

```
100
```

Sistema

```text
Troco:

R$ 22.50

Venda concluída com sucesso.
```

---

# Fluxo interno

```text
Menu

↓

Caixa

↓

Localiza Produto

↓

Quantidade

↓

Subtotal

↓

Atualiza Total

↓

Novo Produto?

↓

Sim

↓

Repete

↓

Não (.)

↓

Recebimento

↓

Troco

↓

Salvar Venda

↓

Salvar Itens

↓

Atualizar Estoque
```

---

# Classes

## Database

```cpp
class Database {

private:

    sqlite3* db;

public:

    bool conectar();

    void fechar();

    bool executar(std::string sql);

};
```

---

## Fornecedor

```cpp
class Fornecedor {

public:

    int id;
    std::string nome;
    std::string telefone;
    std::string email;

    void inserir();

    void listar();

    void alterar();

    void excluir();

};
```

---

## Cliente

Mesmo padrão.

---

## Item

```cpp
class Item {

public:

    int id;

    std::string nome;

    std::string marca;

    double preco;

    int estoque;

    int fornecedor;

    void inserir();

    void listar();

    void alterar();

    void excluir();

    bool localizarPorCodigo();

    bool localizarPorNome();

};
```

---

## VendaItem

```cpp
class VendaItem {

public:

    Item produto;

    int quantidade;

    double subtotal;

};
```

---

## Venda

```cpp
class Venda {

public:

    std::vector<VendaItem> itens;

    double total;

    double recebido;

    double troco;

    void adicionarItem();

    void finalizar();

};
```

---

# Organização do Caixa

```cpp
Venda venda;

while (true)
{
    string pesquisa;

    cin >> pesquisa;

    if (pesquisa == ".")
        break;

    Item produto;

    localizarProduto(pesquisa);

    int qtd;

    cin >> qtd;

    venda.adicionarItem(produto, qtd);

    mostrarCarrinho();
}

venda.finalizar();
```

---

# Recursos interessantes para incrementar

* Busca por parte do nome (`LIKE '%dove%'`).
* Controle de estoque (impede vender sem estoque).
* Cancelamento de item da venda.
* Desconto percentual.
* Desconto em valor.
* Cadastro de categorias (Maquiagem, Cabelos, Perfumes etc.).
* Relatório de vendas por período.
* Relatório de produtos mais vendidos.
* Relatório de estoque baixo.
* Impressão de cupom fiscal em texto.
* Backup do banco SQLite.
* Login de operador de caixa.
* Uso de cores no console para destacar mensagens.
* Geração de código de barras ou QR Code para os produtos.

Esse conjunto de funcionalidades resulta em um sistema de aproximadamente **2.500 a 4.000 linhas de código**, 
organizado em múltiplos arquivos, servindo como um projeto completo de CRUD com SQLite3 em C++.

