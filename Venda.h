#pragma once

#include <vector>
#include "VendaItem.h"
#include "Database.h"

class Venda {

public:

    std::vector<VendaItem> itens;

    double total    = 0.0;
    double recebido = 0.0;
    double troco    = 0.0;

    void adicionarItem(const Item& produto, int quantidade);

    void mostrarCarrinho() const;

    void finalizar(Database& db);

};
