## Loja de Produtos de Beleza

Sistema de gerenciamento de uma loja de beleza desenvolvido em **C++** com banco de dados **SQLite3**.

---

### Funcionalidades

- Cadastro de fornecedores (novo, listar, alterar, excluir)
- Cadastro de clientes (novo, listar, alterar, excluir)
- Cadastro de itens/produtos (novo, listar, alterar, excluir)
- Caixa com carrinho de compras, localização de produto por código ou nome
- Registro da venda com cálculo de troco
- Atualização automática de estoque ao finalizar venda

---

### Dependências

- Compilador C++17 (g++ ou clang++)
- Biblioteca SQLite3

**Ubuntu/Debian:**

```bash
sudo apt install g++ libsqlite3-dev
```

---

### Compilação

```bash
g++ -std=c++17 -o loja main.cpp Database.cpp Fornecedor.cpp Cliente.cpp Item.cpp VendaItem.cpp Venda.cpp Caixa.cpp Menu.cpp -lsqlite3
```

---

### Execução

```bash
./loja
```

O arquivo `loja.db` é criado automaticamente na primeira execução com todas as tabelas necessárias.

---

### Estrutura do projeto

```
LojaBeleza/
├── main.cpp
├── Menu.cpp / Menu.h
├── Database.cpp / Database.h
├── Fornecedor.cpp / Fornecedor.h
├── Cliente.cpp / Cliente.h
├── Item.cpp / Item.h
├── Caixa.cpp / Caixa.h
├── Venda.cpp / Venda.h
├── VendaItem.cpp / VendaItem.h
├── banco.sql
└── loja.db
```
