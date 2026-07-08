#pragma once

#include <string>
#include "Database.h"

class Item {

public:

    int id = 0;
    std::string nome;
    std::string marca;
    double preco = 0.0;
    int estoque = 0;
    int fornecedor_id = 0;

    void inserir(Database& db);

    void listar(Database& db);

    void alterar(Database& db);

    void excluir(Database& db);

    bool localizarPorCodigo(Database& db, int codigo);

    bool localizarPorNome(Database& db, const std::string& pesquisa);

};
