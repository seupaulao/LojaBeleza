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
