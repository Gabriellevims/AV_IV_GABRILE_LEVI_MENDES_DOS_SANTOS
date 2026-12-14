#ifndef CARRINHO_H
#define CARRINHO_H

#include <memory>
#include <string>
#include <vector>

extern const double VALOR_MAXIMO;
extern const int LIMITE_MAXIMO_ITENS;

double normalizarCentavos(double valor);
std::string formatarNumero(double valor);
std::string formatarValor(double valor);
std::string formatarPercentual(double valor);
std::string removerEspacos(const std::string& texto);
std::string paraMinusculas(const std::string& texto);
bool formatoDecimalValido(const std::string& entrada);

bool lerTexto(const std::string& mensagem, std::string& valor);
bool lerInteiro(const std::string& mensagem, int minimo, int maximo, int& valor);
bool lerDouble(const std::string& mensagem, double minimo, double maximo, double& valor, bool normalizarMoeda = false);

class IOperacoesCarrinho
{
public:
    virtual ~IOperacoesCarrinho() {}

    virtual bool adicionarItem(const std::string& nome, double preco, int qtd) = 0;
    virtual bool removerItem(const std::string& nome) = 0;
    virtual double consultarTotal() const = 0;
    virtual void exibirCarrinho() const = 0;
};

class IDesconto
{
public:
    virtual ~IDesconto() {}

    virtual void aplicarDesconto() = 0;
};


class Carrinho : public IOperacoesCarrinho
{
private:
    struct RegistroItem
    {
        std::string nome;
        double precoUnitario;
        int quantidade;
    };

    std::string codigo;
    std::string cliente;
    double total;
    std::vector<std::string> itens;
    std::vector<std::string> historico;
    std::vector<RegistroItem> registrosItens;

    std::string formatarDescricaoItem(const RegistroItem& item) const;
    double calcularSubtotalBruto() const;
    void recalcularTotal();

protected:
    void registrarInterno(const std::string& descricao);
    bool validarDadosItem(const std::string& nome, double preco, int qtd);
    bool adicionarItemBase(const std::string& nome, double preco, int qtd);
    double obterTotalInterno() const;
    void definirTotalInterno(double novoTotal);
    virtual void aoAlterarItens();

public:
    Carrinho(const std::string& codigo, const std::string& cliente);
    virtual ~Carrinho() {}

    const std::string& getCodigo() const;
    const std::string& getCliente() const;
    int obterQuantidadeTotalItens() const;
    bool estaVazio() const;

    bool adicionarItem(const std::string& nome, double preco, int qtd) override = 0;
    bool removerItem(const std::string& nome) override;
    double consultarTotal() const override;
    void exibirCarrinho() const override;

    void registrarOperacao(const std::string& descricao);
    void exibirHistorico() const;
};


class CarrinhoComum : public Carrinho
{
private:
    int limiteItens;

public:
    CarrinhoComum(const std::string& codigo, const std::string& cliente, int limiteItens);

    int getLimiteItens() const;

    bool adicionarItem(const std::string& nome, double preco, int qtd) override;
    void exibirCarrinho() const override;
};


class CarrinhoPremium : public Carrinho, public IDesconto
{
private:
    double taxaDesconto;
    bool descontoAplicado;
    double ultimoDesconto;

protected:
    void aoAlterarItens() override;

public:
    CarrinhoPremium(const std::string& codigo, const std::string& cliente, double taxaDesconto);

    double getTaxaDesconto() const;
    bool possuiDescontoAplicado() const;

    bool adicionarItem(const std::string& nome, double preco, int qtd) override;
    void aplicarDesconto() override;
    void exibirCarrinho() const override;
};

void exibirMenu();
Carrinho* buscarCarrinho(const std::vector<std::unique_ptr<Carrinho>>& carrinhos,
                         const std::string& codigo);

bool cadastrarCarrinho(std::vector<std::unique_ptr<Carrinho>>& carrinhos,
                       std::vector<std::string>& historicoSistema);
bool adicionarProduto(std::vector<std::unique_ptr<Carrinho>>& carrinhos,
                      std::vector<std::string>& historicoSistema);
bool removerProduto(std::vector<std::unique_ptr<Carrinho>>& carrinhos,
                    std::vector<std::string>& historicoSistema);
bool consultarTotalCarrinho(std::vector<std::unique_ptr<Carrinho>>& carrinhos,
                            std::vector<std::string>& historicoSistema);
bool aplicarDescontoCarrinho(std::vector<std::unique_ptr<Carrinho>>& carrinhos,
                             std::vector<std::string>& historicoSistema);
bool exibirUmCarrinho(const std::vector<std::unique_ptr<Carrinho>>& carrinhos,
                      std::vector<std::string>& historicoSistema);
void listarCarrinhos(const std::vector<std::unique_ptr<Carrinho>>& carrinhos);
bool exibirHistoricoCarrinho(const std::vector<std::unique_ptr<Carrinho>>& carrinhos,
                             std::vector<std::string>& historicoSistema);
void exibirHistoricoSistema(const std::vector<std::string>& historicoSistema);

#endif