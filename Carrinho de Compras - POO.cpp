#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>

using namespace std;

class IOperacoesCarrinho {
public:
    virtual bool adicionarItem(string nome, double preco, int qtd) = 0;
    virtual bool removerItem(string nome) = 0;
    virtual double consultarTotal() = 0;
    virtual void exibirCarrinho() = 0;
    virtual ~IOperacoesCarrinho() {}
};

class IDesconto {
public:
    virtual void aplicarDesconto() = 0;
    virtual ~IDesconto() {}
};

class Carrinho : public IOperacoesCarrinho {
protected:
    string codigo;
    string cliente;
    double total;
    vector<string> itens;
    vector<string> historico;

    vector<string> nomesProdutos;
    vector<double> subtotaisProdutos;
    vector<int> quantidadesProdutos;

    string formatarValor(double valor) {
        ostringstream out;
        out << fixed << setprecision(2) << valor;
        return out.str();
    }

    void registrarHistorico(string acao) {
        historico.push_back(acao);
    }

public:
    Carrinho(string codigo, string cliente) {
        this->codigo = codigo;
        this->cliente = cliente;
        this->total = 0.0;
        registrarHistorico("Carrinho criado para o cliente: " + cliente);
    }

    string getCodigo() {
        return codigo;
    }

    string getCliente() {
        return cliente;
    }

    int getQuantidadeTotalItens() {
        int soma = 0;
        for (size_t i = 0; i < quantidadesProdutos.size(); i++) {
            soma += quantidadesProdutos[i];
        }
        return soma;
    }

    virtual bool adicionarItem(string nome, double preco, int qtd) = 0;

    bool removerItem(string nome) override {
        for (size_t i = 0; i < nomesProdutos.size(); i++) {
            if (nomesProdutos[i] == nome) {
                total -= subtotaisProdutos[i];
                if (total < 0.001) {
                    total = 0.0;
                }

                nomesProdutos.erase(nomesProdutos.begin() + i);
                subtotaisProdutos.erase(subtotaisProdutos.begin() + i);
                quantidadesProdutos.erase(quantidadesProdutos.begin() + i);
                itens.erase(itens.begin() + i);

                registrarHistorico("Item removido: " + nome);
                return true;
            }
        }
        registrarHistorico("Falha ao remover item nao encontrado: " + nome);
        return false;
    }

    double consultarTotal() override {
        registrarHistorico("Consulta de total realizada: R$ " + formatarValor(total));
        return total;
    }

    void exibirCarrinho() override {
        cout << "Codigo: " << codigo << endl;
        cout << "Cliente: " << cliente << endl;
        cout << "Itens no carrinho:" << endl;
        if (itens.empty()) {
            cout << "  (Carrinho vazio)" << endl;
        } else {
            for (size_t i = 0; i < itens.size(); i++) {
                cout << "  - " << itens[i] << endl;
            }
        }
        cout << fixed << setprecision(2);
        cout << "Total atual: R$ " << total << endl;
    }

    void exibirHistorico() {
        cout << "--- Historico de Transacoes (" << codigo << ") ---" << endl;
        for (size_t i = 0; i < historico.size(); i++) {
            cout << i + 1 << ". " << historico[i] << endl;
        }
    }
};

class CarrinhoComum : public Carrinho {
private:
    int limiteItens;

public:
    CarrinhoComum(string codigo, string cliente, int limiteItens)
        : Carrinho(codigo, cliente) {
        this->limiteItens = limiteItens;
        registrarHistorico("Tipo: Carrinho Comum (Limite: " + to_string(limiteItens) + " itens)");
    }

    bool adicionarItem(string nome, double preco, int qtd) override {
        if (preco <= 0 || qtd <= 0) {
            cout << "Preco e quantidade devem ser maiores que zero!" << endl;
            return false;
        }

        if (getQuantidadeTotalItens() + qtd > limiteItens) {
            cout << "Erro: Limite de " << limiteItens << " itens atingido no Carrinho Comum!" << endl;
            registrarHistorico("Tentativa bloqueada (limite excedido): " + nome);
            return false;
        }

        double subtotal = preco * qtd;
        total += subtotal;

        string descricao = nome + " | Qtd: " + to_string(qtd) +
                           " | Unit: R$ " + formatarValor(preco) +
                           " | Subtotal: R$ " + formatarValor(subtotal);

        itens.push_back(descricao);
        nomesProdutos.push_back(nome);
        subtotaisProdutos.push_back(subtotal);
        quantidadesProdutos.push_back(qtd);

        registrarHistorico("Adicionado: " + descricao);
        return true;
    }

    void exibirCarrinho() override {
        cout << "\n=========================================" << endl;
        cout << "           CARRINHO COMUM                " << endl;
        cout << "=========================================" << endl;
        cout << "Limite de itens: " << getQuantidadeTotalItens() << "/" << limiteItens << endl;
        Carrinho::exibirCarrinho();
        exibirHistorico();
        cout << "=========================================" << endl;
    }
};

class CarrinhoPremium : public Carrinho, public IDesconto {
private:
    double taxaDesconto;
    bool descontoAplicado;

public:
    CarrinhoPremium(string codigo, string cliente, double taxaDesconto)
        : Carrinho(codigo, cliente) {
        this->taxaDesconto = taxaDesconto;
        this->descontoAplicado = false;
        registrarHistorico("Tipo: Carrinho Premium (Desconto: " + formatarValor(taxaDesconto) + "%)");
    }

    bool adicionarItem(string nome, double preco, int qtd) override {
        if (preco <= 0 || qtd <= 0) {
            cout << "Preco e quantidade devem ser maiores que zero!" << endl;
            return false;
        }

        double subtotal = preco * qtd;
        total += subtotal;

        string descricao = nome + " | Qtd: " + to_string(qtd) +
                           " | Unit: R$ " + formatarValor(preco) +
                           " | Subtotal: R$ " + formatarValor(subtotal);

        itens.push_back(descricao);
        nomesProdutos.push_back(nome);
        subtotaisProdutos.push_back(subtotal);
        quantidadesProdutos.push_back(qtd);

        registrarHistorico("Adicionado (sem limite): " + descricao);
        return true;
    }

    void aplicarDesconto() override {
        if (total <= 0) {
            cout << "Carrinho vazio! Adicione produtos antes de aplicar desconto." << endl;
            return;
        }

        if (descontoAplicado) {
            cout << "O desconto ja foi aplicado neste carrinho!" << endl;
            return;
        }

        double valorDesconto = total * (taxaDesconto / 100.0);
        total -= valorDesconto;
        descontoAplicado = true;

        cout << fixed << setprecision(2);
        cout << "Desconto de " << taxaDesconto << "% aplicado! (-R$ " << valorDesconto << ")" << endl;
        cout << "Novo total: R$ " << total << endl;

        registrarHistorico("Desconto de " + formatarValor(taxaDesconto) + "% aplicado (-R$ " + formatarValor(valorDesconto) + ")");
    }

    void exibirCarrinho() override {
        cout << "\n=========================================" << endl;
        cout << "          CARRINHO PREMIUM               " << endl;
        cout << "=========================================" << endl;
        cout << fixed << setprecision(2);
        cout << "Taxa de desconto: " << taxaDesconto << "%" << endl;
        Carrinho::exibirCarrinho();
        exibirHistorico();
        cout << "=========================================" << endl;
    }
};

Carrinho* buscarCarrinho(vector<Carrinho*>& carrinhos, string codigo) {
    for (size_t i = 0; i < carrinhos.size(); i++) {
        if (carrinhos[i]->getCodigo() == codigo) {
            return carrinhos[i];
        }
    }
    return nullptr;
}

int main() {
    vector<Carrinho*> carrinhos;
    int opcao = -1;

    while (opcao != 0) {
        cout << "\n========== LOJA VIRTUAL - CARRINHOS ==========" << endl;
        cout << "1 - Cadastrar Carrinho Comum" << endl;
        cout << "2 - Cadastrar Carrinho Premium" << endl;
        cout << "3 - Adicionar produto ao carrinho" << endl;
        cout << "4 - Remover produto do carrinho" << endl;
        cout << "5 - Consultar total do carrinho" << endl;
        cout << "6 - Exibir carrinho e historico" << endl;
        cout << "7 - Aplicar desconto (Apenas Premium)" << endl;
        cout << "8 - Listar carrinhos cadastrados" << endl;
        cout << "0 - Sair" << endl;
        cout << "Escolha uma opcao: ";

        if (!(cin >> opcao)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Entrada invalida! Digite um numero." << endl;
            continue;
        }

        if (opcao == 1) {
            string codigo, cliente;
            int limite;
            cout << "Codigo do carrinho: ";
            getline(cin >> ws, codigo);

            if (buscarCarrinho(carrinhos, codigo) != nullptr) {
                cout << "Ja existe um carrinho com esse codigo!" << endl;
                continue;
            }

            cout << "Nome do cliente: ";
            getline(cin >> ws, cliente);
            cout << "Limite maximo de itens: ";
            cin >> limite;

            if (limite <= 0) {
                cout << "O limite deve ser maior que zero!" << endl;
                continue;
            }

            carrinhos.push_back(new CarrinhoComum(codigo, cliente, limite));
            cout << "Carrinho Comum cadastrado com sucesso!" << endl;

        } else if (opcao == 2) {
            string codigo, cliente;
            double taxa;
            cout << "Codigo do carrinho: ";
            getline(cin >> ws, codigo);

            if (buscarCarrinho(carrinhos, codigo) != nullptr) {
                cout << "Ja existe um carrinho com esse codigo!" << endl;
                continue;
            }

            cout << "Nome do cliente: ";
            getline(cin >> ws, cliente);
            cout << "Taxa de desconto (%): ";
            cin >> taxa;

            if (taxa <= 0 || taxa > 100) {
                cout << "Taxa invalida! Informe um valor entre 1 e 100." << endl;
                continue;
            }

            carrinhos.push_back(new CarrinhoPremium(codigo, cliente, taxa));
            cout << "Carrinho Premium cadastrado com sucesso!" << endl;

        } else if (opcao == 3) {
            string codigo, nome;
            double preco;
            int qtd;
            cout << "Codigo do carrinho: ";
            getline(cin >> ws, codigo);

            Carrinho* c = buscarCarrinho(carrinhos, codigo);
            if (c == nullptr) {
                cout << "Carrinho nao encontrado!" << endl;
                continue;
            }

            cout << "Nome do produto: ";
            getline(cin >> ws, nome);
            cout << "Preco unitario: R$ ";
            cin >> preco;
            cout << "Quantidade: ";
            cin >> qtd;

            if (c->adicionarItem(nome, preco, qtd)) {
                cout << "Produto adicionado com sucesso!" << endl;
            }

        } else if (opcao == 4) {
            string codigo, nome;
            cout << "Codigo do carrinho: ";
            getline(cin >> ws, codigo);

            Carrinho* c = buscarCarrinho(carrinhos, codigo);
            if (c == nullptr) {
                cout << "Carrinho nao encontrado!" << endl;
                continue;
            }

            cout << "Nome do produto para remover: ";
            getline(cin >> ws, nome);

            if (c->removerItem(nome)) {
                cout << "Produto removido com sucesso!" << endl;
            } else {
                cout << "Produto nao encontrado nesse carrinho!" << endl;
            }

        } else if (opcao == 5) {
            string codigo;
            cout << "Codigo do carrinho: ";
            getline(cin >> ws, codigo);

            Carrinho* c = buscarCarrinho(carrinhos, codigo);
            if (c == nullptr) {
                cout << "Carrinho nao encontrado!" << endl;
                continue;
            }

            cout << fixed << setprecision(2);
            cout << "Total do carrinho (" << c->getCodigo() << "): R$ " << c->consultarTotal() << endl;

        } else if (opcao == 6) {
            string codigo;
            cout << "Codigo do carrinho: ";
            getline(cin >> ws, codigo);

            Carrinho* c = buscarCarrinho(carrinhos, codigo);
            if (c == nullptr) {
                cout << "Carrinho nao encontrado!" << endl;
                continue;
            }

            c->exibirCarrinho();

        } else if (opcao == 7) {
            string codigo;
            cout << "Codigo do carrinho: ";
            getline(cin >> ws, codigo);

            Carrinho* c = buscarCarrinho(carrinhos, codigo);
            if (c == nullptr) {
                cout << "Carrinho nao encontrado!" << endl;
                continue;
            }

            IDesconto* carrinhoComDesconto = dynamic_cast<IDesconto*>(c);
            if (carrinhoComDesconto != nullptr) {
                carrinhoComDesconto->aplicarDesconto();
            } else {
                cout << "Operacao invalida: Apenas Carrinho Premium possui desconto!" << endl;
            }

        } else if (opcao == 8) {
            if (carrinhos.empty()) {
                cout << "Nenhum carrinho cadastrado ainda." << endl;
            } else {
                cout << "\n--- Carrinhos Cadastrados ---" << endl;
                for (size_t i = 0; i < carrinhos.size(); i++) {
                    cout << "Codigo: " << carrinhos[i]->getCodigo()
                         << " | Cliente: " << carrinhos[i]->getCliente() << endl;
                }
            }

        } else if (opcao == 0) {
            cout << "Encerrando sistema..." << endl;
        } else {
            cout << "Opcao invalida!" << endl;
        }
    }

    for (size_t i = 0; i < carrinhos.size(); i++) {
        delete carrinhos[i];
    }

    return 0;
}