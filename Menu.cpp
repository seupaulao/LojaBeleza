#include "Menu.h"
#include "Fornecedor.h"
#include "Cliente.h"
#include "Item.h"
#include "Caixa.h"
#include <iostream>
#include <algorithm>
#include <cctype>

static std::string lerOpcao(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    std::getline(std::cin, s);
    if (!s.empty()) s[0] = std::toupper(static_cast<unsigned char>(s[0]));
    return s;
}

// ── Menu Fornecedor ─────────────────────────────────────────
void Menu::menuFornecedor(Database& db) {

    while (true) {

        std::cout << "\n=============================\n";
        std::cout << "CADASTRO DE FORNECEDOR\n";
        std::cout << "=============================\n";
        std::cout << "[A] Novo\n";
        std::cout << "[B] Listar\n";
        std::cout << "[C] Alterar\n";
        std::cout << "[D] Excluir\n";
        std::cout << "[V] Voltar\n";

        std::string op = lerOpcao("\nOpção: ");

        Fornecedor f;

        if (op == "A")      f.inserir(db);
        else if (op == "B") f.listar(db);
        else if (op == "C") f.alterar(db);
        else if (op == "D") f.excluir(db);
        else if (op == "V") return;
        else std::cout << "Opção inválida.\n";
    }
}

// ── Menu Cliente ────────────────────────────────────────────
void Menu::menuCliente(Database& db) {

    while (true) {

        std::cout << "\n=============================\n";
        std::cout << "CADASTRO DE CLIENTE\n";
        std::cout << "=============================\n";
        std::cout << "[A] Novo\n";
        std::cout << "[B] Listar\n";
        std::cout << "[C] Alterar\n";
        std::cout << "[D] Excluir\n";
        std::cout << "[V] Voltar\n";

        std::string op = lerOpcao("\nOpção: ");

        Cliente c;

        if (op == "A")      c.inserir(db);
        else if (op == "B") c.listar(db);
        else if (op == "C") c.alterar(db);
        else if (op == "D") c.excluir(db);
        else if (op == "V") return;
        else std::cout << "Opção inválida.\n";
    }
}

// ── Menu Item ───────────────────────────────────────────────
void Menu::menuItem(Database& db) {

    while (true) {

        std::cout << "\n=============================\n";
        std::cout << "CADASTRO DE ITEM\n";
        std::cout << "=============================\n";
        std::cout << "[A] Novo\n";
        std::cout << "[B] Listar\n";
        std::cout << "[C] Alterar\n";
        std::cout << "[D] Excluir\n";
        std::cout << "[V] Voltar\n";

        std::string op = lerOpcao("\nOpção: ");

        Item item;

        if (op == "A")      item.inserir(db);
        else if (op == "B") item.listar(db);
        else if (op == "C") item.alterar(db);
        else if (op == "D") item.excluir(db);
        else if (op == "V") return;
        else std::cout << "Opção inválida.\n";
    }
}

// ── Menu Caixa ──────────────────────────────────────────────
void Menu::menuCaixa(Database& db) {

    Caixa cx;
    cx.abrir(db);
}

// ── Menu Principal ──────────────────────────────────────────
void Menu::principal(Database& db) {

    while (true) {

        std::cout << "\n====================================\n";
        std::cout << "     LOJA DE PRODUTOS DE BELEZA\n";
        std::cout << "====================================\n";
        std::cout << "[A] Cadastro Fornecedor\n";
        std::cout << "[B] Cadastro Item\n";
        std::cout << "[C] Cadastro Cliente\n";
        std::cout << "[D] Caixa\n";
        std::cout << "[Q] Sair\n";

        std::string op = lerOpcao("\nOpção: ");

        if (op == "A")      menuFornecedor(db);
        else if (op == "B") menuItem(db);
        else if (op == "C") menuCliente(db);
        else if (op == "D") menuCaixa(db);
        else if (op == "Q") break;
        else std::cout << "Opção inválida.\n";
    }
}
