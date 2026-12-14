#include "Carrinho.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>

using namespace std;

const double VALOR_MAXIMO = 1000000000000.0;
const int LIMITE_MAXIMO_ITENS = 1000;

double normalizarCentavos(double valor)
{
    if (!isfinite(valor))
    {
        return valor;
    }

    double resultado = round(valor * 100.0) / 100.0;

    if (resultado == 0.0)
    {
        return 0.0;
    }

    return resultado;
}

string formatarNumero(double valor)
{
    if (valor == 0.0)
    {
        valor = 0.0;
    }

    ostringstream saida;
    saida << fixed << setprecision(2) << valor;
    return saida.str();
}

string formatarValor(double valor)
{
    return "R$ " + formatarNumero(valor);
}

string formatarPercentual(double valor)
{
    if (valor == 0.0)
    {
        valor = 0.0;
    }

    ostringstream saida;
    saida << fixed << setprecision(6) << valor;
    string texto = saida.str();

    size_t ponto = texto.find('.');
    if (ponto != string::npos)
    {
        while (!texto.empty() && texto.back() == '0')
        {
            texto.pop_back();
        }

        if (!texto.empty() && texto.back() == '.')
        {
            texto.pop_back();
        }
    }

    return texto;
}

string removerEspacos(const string& texto)
{
    size_t inicio = texto.find_first_not_of(" \t\n\r");
    if (inicio == string::npos)
    {
        return "";
    }

    size_t fim = texto.find_last_not_of(" \t\n\r");
    return texto.substr(inicio, fim - inicio + 1);
}

string paraMinusculas(const string& texto)
{
    string resultado = texto;
    for (size_t i = 0; i < resultado.size(); i++)
    {
        resultado[i] = static_cast<char>(tolower(static_cast<unsigned char>(resultado[i])));
    }

    return resultado;
}

bool formatoDecimalValido(const string& entrada)
{
    if (entrada.empty())
    {
        return false;
    }

    size_t i = 0;
    if (entrada[i] == '+' || entrada[i] == '-')
    {
        i++;
    }

    if (i == entrada.size())
    {
        return false;
    }

    size_t digitosAntes = 0;
    while (i < entrada.size() && isdigit(static_cast<unsigned char>(entrada[i])))
    {
        digitosAntes++;
        i++;
    }

    if (digitosAntes == 0)
    {
        return false;
    }

    if (i == entrada.size())
    {
        return true;
    }

    if (entrada[i] != '.' && entrada[i] != ',')
    {
        return false;
    }

    i++;
    size_t digitosDepois = 0;
    while (i < entrada.size() && isdigit(static_cast<unsigned char>(entrada[i])))
    {
        digitosDepois++;
        i++;
    }

    return i == entrada.size() && digitosDepois >= 1;
}

bool lerTexto(const string& mensagem, string& valor)
{
    while (true)
    {
        cout << mensagem;

        if (!getline(cin, valor))
        {
            return false;
        }

        valor = removerEspacos(valor);

        if (!valor.empty())
        {
            return true;
        }

        cout << "Entrada invalida. O campo nao pode ficar vazio.\n";
    }
}

bool lerInteiro(const string& mensagem, int minimo, int maximo, int& valor)
{
    while (true)
    {
        string entrada;
        cout << mensagem;

        if (!getline(cin, entrada))
        {
            return false;
        }

        entrada = removerEspacos(entrada);

        try
        {
            size_t posicao = 0;
            int numero = stoi(entrada, &posicao);

            if (posicao != entrada.size())
            {
                throw invalid_argument("caracteres extras");
            }

            if (numero < minimo || numero > maximo)
            {
                cout << "Valor invalido. Digite um numero entre "
                     << minimo << " e " << maximo << ".\n";
                continue;
            }

            valor = numero;
            return true;
        }
        catch (const out_of_range&)
        {
            cout << "Valor invalido. Digite um numero entre "
                 << minimo << " e " << maximo << ".\n";
        }
        catch (const invalid_argument&)
        {
            cout << "Entrada invalida. Digite apenas um numero inteiro ("
                 << minimo << "-" << maximo << ").\n";
        }
    }
}

bool lerDouble(const string& mensagem, double minimo, double maximo, double& valor,
               bool normalizarMoeda)
{
    while (true)
    {
        string entrada;
        cout << mensagem;

        if (!getline(cin, entrada))
        {
            return false;
        }

        entrada = removerEspacos(entrada);

        if (!formatoDecimalValido(entrada))
        {
            cout << "Entrada invalida. Digite um valor numerico valido.\n";
            continue;
        }

        replace(entrada.begin(), entrada.end(), ',', '.');

        try
        {
            size_t posicao = 0;
            double numero = stod(entrada, &posicao);

            if (posicao != entrada.size() || !isfinite(numero))
            {
                cout << "Entrada invalida. Digite um valor numerico valido.\n";
                continue;
            }

            if (numero == 0.0)
            {
                numero = 0.0;
            }

            if (numero < minimo || numero > maximo)
            {
                cout << "Valor fora do limite permitido. Digite um valor entre "
                     << (normalizarMoeda ? formatarNumero(minimo) : formatarPercentual(minimo))
                     << " e "
                     << (normalizarMoeda ? formatarNumero(maximo) : formatarPercentual(maximo))
                     << ".\n";
                continue;
            }

            valor = normalizarMoeda ? normalizarCentavos(numero) : numero;
            return true;
        }
        catch (const exception&)
        {
            cout << "Entrada invalida. Digite um valor numerico valido.\n";
        }
    }
}


Carrinho::Carrinho(const string& codigo, const string& cliente)
    : codigo(codigo), cliente(cliente), total(0.0)
{
    registrarInterno("Carrinho criado para o cliente " + cliente + ".");
}

string Carrinho::formatarDescricaoItem(const RegistroItem& item) const
{
    double subtotal = normalizarCentavos(item.precoUnitario * static_cast<double>(item.quantidade));
    return item.nome + " (x" + to_string(item.quantidade) + ") - " +
           formatarValor(item.precoUnitario) + " un. | Subtotal: " +
           formatarValor(subtotal);
}

double Carrinho::calcularSubtotalBruto() const
{
    double soma = 0.0;
    for (size_t i = 0; i < registrosItens.size(); i++)
    {
        double subtotal = normalizarCentavos(
            registrosItens[i].precoUnitario * static_cast<double>(registrosItens[i].quantidade));
        soma = normalizarCentavos(soma + subtotal);
    }

    return soma;
}

void Carrinho::recalcularTotal()
{
    total = calcularSubtotalBruto();
    aoAlterarItens();
}

void Carrinho::registrarInterno(const string& descricao)
{
    historico.push_back(descricao);
}

bool Carrinho::validarDadosItem(const string& nome, double preco, int qtd)
{
    string nomeLimpo = removerEspacos(nome);
    if (nomeLimpo.empty())
    {
        registrarInterno("Adicao recusada: nome do produto vazio.");
        cout << "Item nao adicionado. O nome do produto nao pode ficar vazio.\n";
        return false;
    }

    if (!isfinite(preco) || normalizarCentavos(preco) <= 0.0)
    {
        registrarInterno("Adicao recusada (" + nomeLimpo + "): preco invalido.");
        cout << "Item nao adicionado. O preco deve ser maior que zero.\n";
        return false;
    }

    if (qtd <= 0)
    {
        registrarInterno("Adicao recusada (" + nomeLimpo + "): quantidade invalida.");
        cout << "Item nao adicionado. A quantidade deve ser maior que zero.\n";
        return false;
    }

    return true;
}

bool Carrinho::adicionarItemBase(const string& nome, double preco, int qtd)
{
    string nomeLimpo = removerEspacos(nome);
    double precoNormalizado = normalizarCentavos(preco);

    int quantidadeAtual = obterQuantidadeTotalItens();
    if (qtd > numeric_limits<int>::max() - quantidadeAtual)
    {
        registrarInterno("Adicao recusada (" + nomeLimpo + "): limite numerico de quantidade excedido.");
        cout << "Item nao adicionado. A quantidade total ultrapassaria o limite do sistema.\n";
        return false;
    }

    double subtotalItem = normalizarCentavos(precoNormalizado * static_cast<double>(qtd));
    double novoSubtotal = normalizarCentavos(calcularSubtotalBruto() + subtotalItem);

    if (!isfinite(subtotalItem) || !isfinite(novoSubtotal) || novoSubtotal > VALOR_MAXIMO)
    {
        registrarInterno("Adicao recusada (" + nomeLimpo + "): limite maximo de valor excedido.");
        cout << "Item nao adicionado. O valor total ultrapassaria o limite do sistema.\n";
        return false;
    }

    string chave = paraMinusculas(nomeLimpo);
    bool mesclado = false;

    for (size_t i = 0; i < registrosItens.size(); i++)
    {
        if (paraMinusculas(registrosItens[i].nome) == chave &&
            fabs(registrosItens[i].precoUnitario - precoNormalizado) < 1e-9)
        {
            registrosItens[i].quantidade += qtd;
            itens[i] = formatarDescricaoItem(registrosItens[i]);
            mesclado = true;
            break;
        }
    }

    if (!mesclado)
    {
        RegistroItem novoItem;
        novoItem.nome = nomeLimpo;
        novoItem.precoUnitario = precoNormalizado;
        novoItem.quantidade = qtd;

        registrosItens.push_back(novoItem);
        itens.push_back(formatarDescricaoItem(novoItem));
    }

    recalcularTotal();

    registrarInterno("Item adicionado: " + nomeLimpo + " (qtd: " + to_string(qtd) +
                     ", preco un.: " + formatarValor(precoNormalizado) +
                     "). Total atual: " + formatarValor(total) + ".");

    cout << "Produto '" << nomeLimpo << "' adicionado com sucesso!\n";
    return true;
}

double Carrinho::obterTotalInterno() const
{
    return total;
}

void Carrinho::definirTotalInterno(double novoTotal)
{
    total = normalizarCentavos(novoTotal);
}

void Carrinho::aoAlterarItens()
{
}

const string& Carrinho::getCodigo() const
{
    return codigo;
}

const string& Carrinho::getCliente() const
{
    return cliente;
}

int Carrinho::obterQuantidadeTotalItens() const
{
    int soma = 0;
    for (size_t i = 0; i < registrosItens.size(); i++)
    {
        soma += registrosItens[i].quantidade;
    }

    return soma;
}

bool Carrinho::estaVazio() const
{
    return registrosItens.empty();
}

bool Carrinho::removerItem(const string& nome)
{
    string nomeLimpo = removerEspacos(nome);

    if (nomeLimpo.empty())
    {
        registrarInterno("Remocao recusada: nome do produto vazio.");
        cout << "Remocao nao realizada. O nome do produto nao pode ficar vazio.\n";
        return false;
    }

    if (registrosItens.empty())
    {
        registrarInterno("Remocao recusada (" + nomeLimpo + "): carrinho vazio.");
        cout << "Remocao nao realizada. O carrinho esta vazio.\n";
        return false;
    }

    string chave = paraMinusculas(nomeLimpo);
    vector<RegistroItem> novosRegistros;
    vector<string> novosItens;
    int quantidadeRemovida = 0;

    for (size_t i = 0; i < registrosItens.size(); i++)
    {
        if (paraMinusculas(registrosItens[i].nome) == chave)
        {
            quantidadeRemovida += registrosItens[i].quantidade;
        }
        else
        {
            novosRegistros.push_back(registrosItens[i]);
            novosItens.push_back(itens[i]);
        }
    }

    if (quantidadeRemovida == 0)
    {
        registrarInterno("Remocao recusada (" + nomeLimpo + "): produto nao encontrado.");
        cout << "Remocao nao realizada. Produto '" << nomeLimpo << "' nao encontrado no carrinho.\n";
        return false;
    }

    registrosItens = novosRegistros;
    itens = novosItens;
    recalcularTotal();

    registrarInterno("Item removido: " + nomeLimpo + " (qtd removida: " +
                     to_string(quantidadeRemovida) + "). Total atual: " +
                     formatarValor(total) + ".");

    cout << "Produto '" << nomeLimpo << "' removido com sucesso!\n";
    return true;
}

double Carrinho::consultarTotal() const
{
    return total;
}

void Carrinho::exibirCarrinho() const
{
    cout << "Codigo: " << codigo << "\n";
    cout << "Cliente: " << cliente << "\n";
    cout << "Quantidade total de itens: " << obterQuantidadeTotalItens() << "\n";
    cout << "Itens:\n";

    if (itens.empty())
    {
        cout << "  (nenhum item adicionado)\n";
    }
    else
    {
        for (size_t i = 0; i < itens.size(); i++)
        {
            cout << "  " << i + 1 << ". " << itens[i] << "\n";
        }
    }

    cout << "Total atual: " << formatarValor(total) << "\n";
}

void Carrinho::registrarOperacao(const string& descricao)
{
    string texto = removerEspacos(descricao);
    if (!texto.empty())
    {
        registrarInterno(texto);
    }
}

void Carrinho::exibirHistorico() const
{
    cout << "\nHistorico do carrinho " << codigo << " - " << cliente << "\n";
    cout << "------------------------------------------------------------\n";

    if (historico.empty())
    {
        cout << "Nenhuma transacao registrada.\n";
        return;
    }

    for (size_t i = 0; i < historico.size(); i++)
    {
        cout << i + 1 << ". " << historico[i] << "\n";
    }
}


CarrinhoComum::CarrinhoComum(const string& codigo, const string& cliente, int limiteItens)
    : Carrinho(codigo, cliente), limiteItens(limiteItens < 1 ? 1 : limiteItens)
{
    registrarInterno("Tipo: Carrinho Comum | Limite de itens definido em " +
                     to_string(this->limiteItens) + ".");
}

int CarrinhoComum::getLimiteItens() const
{
    return limiteItens;
}

bool CarrinhoComum::adicionarItem(const string& nome, double preco, int qtd)
{
    if (!validarDadosItem(nome, preco, qtd))
    {
        return false;
    }

    int quantidadeAtual = obterQuantidadeTotalItens();
    if (qtd > limiteItens - quantidadeAtual)
    {
        registrarInterno("Adicao recusada (" + removerEspacos(nome) +
                         ", qtd: " + to_string(qtd) +
                         "): limite de " + to_string(limiteItens) +
                         " itens excedido (atual: " + to_string(quantidadeAtual) + ").");
        cout << "Item nao adicionado. Limite do carrinho comum excedido ("
             << quantidadeAtual << "/" << limiteItens << " itens).\n";
        return false;
    }

    return adicionarItemBase(nome, preco, qtd);
}

void CarrinhoComum::exibirCarrinho() const
{
    int disponivel = limiteItens - obterQuantidadeTotalItens();
    if (disponivel < 0)
    {
        disponivel = 0;
    }

    cout << "\n========== CARRINHO COMUM ==========\n";
    Carrinho::exibirCarrinho();
    cout << "Limite de itens: " << limiteItens << "\n";
    cout << "Espaco disponivel: " << disponivel << " item(ns)\n";
    cout << "====================================\n";
}


CarrinhoPremium::CarrinhoPremium(const string& codigo, const string& cliente, double taxaDesconto)
    : Carrinho(codigo, cliente),
      taxaDesconto((!isfinite(taxaDesconto) || taxaDesconto < 0.0)
                       ? 0.0
                       : (taxaDesconto > 100.0 ? 100.0 : taxaDesconto)),
      descontoAplicado(false),
      ultimoDesconto(0.0)
{
    registrarInterno("Tipo: Carrinho Premium | Taxa de desconto definida em " +
                     formatarPercentual(this->taxaDesconto) + "%.");
}

void CarrinhoPremium::aoAlterarItens()
{
    if (descontoAplicado)
    {
        descontoAplicado = false;
        ultimoDesconto = 0.0;
        registrarInterno("Desconto anterior redefinido devido a alteracao nos itens do carrinho.");
        cout << "Aviso: os itens foram alterados; o desconto anterior foi redefinido e pode ser reaplicado.\n";
    }
}

double CarrinhoPremium::getTaxaDesconto() const
{
    return taxaDesconto;
}

bool CarrinhoPremium::possuiDescontoAplicado() const
{
    return descontoAplicado;
}

bool CarrinhoPremium::adicionarItem(const string& nome, double preco, int qtd)
{
    if (!validarDadosItem(nome, preco, qtd))
    {
        return false;
    }

    return adicionarItemBase(nome, preco, qtd);
}

void CarrinhoPremium::aplicarDesconto()
{
    double totalAtual = obterTotalInterno();

    if (estaVazio() || totalAtual <= 0.0)
    {
        registrarInterno("Aplicacao de desconto recusada: carrinho sem valor para descontar.");
        cout << "Desconto nao aplicado. O carrinho precisa ter itens com valor maior que zero.\n";
        return;
    }

    if (taxaDesconto <= 0.0)
    {
        registrarInterno("Aplicacao de desconto recusada: taxa de desconto igual a 0%.");
        cout << "Desconto nao aplicado. A taxa de desconto cadastrada e 0%.\n";
        return;
    }

    if (descontoAplicado)
    {
        registrarInterno("Aplicacao de desconto recusada: desconto ja aplicado aos itens atuais.");
        cout << "Desconto nao aplicado. O desconto ja foi aplicado aos itens atuais do carrinho.\n";
        return;
    }

    double valorDesconto = normalizarCentavos(totalAtual * (taxaDesconto / 100.0));
    double novoTotal = normalizarCentavos(totalAtual - valorDesconto);

    if (novoTotal < 0.0)
    {
        novoTotal = 0.0;
    }

    definirTotalInterno(novoTotal);
    descontoAplicado = true;
    ultimoDesconto = valorDesconto;

    registrarInterno("Desconto aplicado (" + formatarPercentual(taxaDesconto) + "%): -" +
                     formatarValor(valorDesconto) + ". Total atual: " +
                     formatarValor(novoTotal) + ".");

    cout << "Desconto de " << formatarPercentual(taxaDesconto) << "% aplicado com sucesso! "
         << "Reducao: " << formatarValor(valorDesconto)
         << " | Novo total: " << formatarValor(novoTotal) << "\n";
}

void CarrinhoPremium::exibirCarrinho() const
{
    cout << "\n========= CARRINHO PREMIUM =========\n";
    Carrinho::exibirCarrinho();
    cout << "Limite de itens: Sem limite\n";
    cout << "Taxa de desconto: " << formatarPercentual(taxaDesconto) << "%\n";
    if (descontoAplicado)
    {
        cout << "Status do desconto: Aplicado (-" << formatarValor(ultimoDesconto) << ")\n";
    }
    else
    {
        cout << "Status do desconto: Nao aplicado\n";
    }
    cout << "====================================\n";
}


namespace
{
    void registrarNoSistema(vector<string>& historicoSistema, const string& descricao)
    {
        historicoSistema.push_back(descricao);
    }

    bool verificarCarrinhosCadastrados(const vector<unique_ptr<Carrinho>>& carrinhos,
                                       vector<string>& historicoSistema,
                                       const string& operacao)
    {
        if (carrinhos.empty())
        {
            cout << "\nNenhum carrinho cadastrado.\n";
            registrarNoSistema(historicoSistema,
                               "Operacao '" + operacao + "' recusada: nenhum carrinho cadastrado.");
            return false;
        }

        return true;
    }

    bool solicitarCarrinho(const vector<unique_ptr<Carrinho>>& carrinhos,
                           vector<string>& historicoSistema,
                           const string& operacao,
                           Carrinho*& carrinhoEncontrado)
    {
        string codigo;

        if (!lerTexto("Digite o codigo do carrinho: ", codigo))
        {
            return false;
        }

        carrinhoEncontrado = buscarCarrinho(carrinhos, codigo);

        if (carrinhoEncontrado == nullptr)
        {
            cout << "Carrinho nao encontrado.\n";
            registrarNoSistema(historicoSistema,
                               "Operacao '" + operacao + "' recusada: carrinho '" +
                               codigo + "' nao encontrado.");
        }

        return true;
    }
}

void exibirMenu()
{
    cout << "\n============= CARRINHO DE COMPRAS ==============\n";
    cout << "1 - Cadastrar carrinho\n";
    cout << "2 - Adicionar produto ao carrinho\n";
    cout << "3 - Remover produto do carrinho\n";
    cout << "4 - Consultar total do carrinho\n";
    cout << "5 - Aplicar desconto (Carrinho Premium)\n";
    cout << "6 - Exibir dados de um carrinho\n";
    cout << "7 - Listar todos os carrinhos\n";
    cout << "8 - Exibir historico de um carrinho\n";
    cout << "9 - Exibir historico geral do sistema\n";
    cout << "0 - Sair\n";
    cout << "================================================\n";
}

Carrinho* buscarCarrinho(const vector<unique_ptr<Carrinho>>& carrinhos, const string& codigo)
{
    for (size_t i = 0; i < carrinhos.size(); i++)
    {
        if (carrinhos[i]->getCodigo() == codigo)
        {
            return carrinhos[i].get();
        }
    }

    return nullptr;
}

bool cadastrarCarrinho(vector<unique_ptr<Carrinho>>& carrinhos,
                       vector<string>& historicoSistema)
{
    int tipo = 0;
    string codigo;
    string cliente;

    cout << "\n============= CADASTRAR CARRINHO ===============\n";
    cout << "1 - Carrinho Comum\n";
    cout << "2 - Carrinho Premium\n";

    if (!lerInteiro("Escolha o tipo de carrinho: ", 1, 2, tipo))
    {
        return false;
    }

    while (true)
    {
        cout << "Codigo do carrinho (ou CANCELAR para desistir): ";

        if (!getline(cin, codigo))
        {
            return false;
        }

        codigo = removerEspacos(codigo);

        if (paraMinusculas(codigo) == "cancelar")
        {
            cout << "Cadastro cancelado.\n";
            registrarNoSistema(historicoSistema, "Cadastro de carrinho cancelado pelo usuario.");
            return true;
        }

        if (codigo.empty())
        {
            cout << "Entrada invalida. O codigo do carrinho nao pode ficar vazio.\n";
            continue;
        }

        if (buscarCarrinho(carrinhos, codigo) != nullptr)
        {
            cout << "Ja existe um carrinho cadastrado com esse codigo. "
                 << "Informe outro codigo ou digite CANCELAR.\n";
            registrarNoSistema(historicoSistema,
                               "Cadastro recusado: codigo '" + codigo + "' ja existe.");
            continue;
        }

        break;
    }

    if (!lerTexto("Nome do cliente: ", cliente))
    {
        return false;
    }

    if (tipo == 1)
    {
        int limite = 0;
        if (!lerInteiro("Limite de itens do carrinho comum: ", 1, LIMITE_MAXIMO_ITENS, limite))
        {
            return false;
        }

        carrinhos.push_back(make_unique<CarrinhoComum>(codigo, cliente, limite));
        registrarNoSistema(historicoSistema,
                           "Carrinho Comum '" + codigo + "' cadastrado para " + cliente +
                           " (limite: " + to_string(limite) + " itens).");
        cout << "Carrinho Comum cadastrado com sucesso!\n";
    }
    else
    {
        double taxa = 0.0;
        if (!lerDouble("Taxa de desconto (%): ", 0.0, 100.0, taxa, false))
        {
            return false;
        }

        carrinhos.push_back(make_unique<CarrinhoPremium>(codigo, cliente, taxa));
        registrarNoSistema(historicoSistema,
                           "Carrinho Premium '" + codigo + "' cadastrado para " + cliente +
                           " (taxa de desconto: " + formatarPercentual(taxa) + "%).");
        cout << "Carrinho Premium cadastrado com sucesso!\n";
    }

    return true;
}

bool adicionarProduto(vector<unique_ptr<Carrinho>>& carrinhos,
                      vector<string>& historicoSistema)
{
    if (!verificarCarrinhosCadastrados(carrinhos, historicoSistema, "Adicionar produto"))
    {
        return true;
    }

    Carrinho* carrinho = nullptr;
    if (!solicitarCarrinho(carrinhos, historicoSistema, "Adicionar produto", carrinho))
    {
        return false;
    }

    if (carrinho == nullptr)
    {
        return true;
    }

    string nome;
    double preco = 0.0;
    int qtd = 0;

    if (!lerTexto("Nome do produto: ", nome))
    {
        return false;
    }

    if (!lerDouble("Preco unitario (R$): ", 0.01, VALOR_MAXIMO, preco, true))
    {
        return false;
    }

    if (!lerInteiro("Quantidade: ", 1, LIMITE_MAXIMO_ITENS, qtd))
    {
        return false;
    }

    IOperacoesCarrinho* operacoes = carrinho;
    bool sucesso = operacoes->adicionarItem(nome, preco, qtd);

    if (sucesso)
    {
        registrarNoSistema(historicoSistema,
                           "Carrinho '" + carrinho->getCodigo() + "': produto '" + nome +
                           "' (qtd: " + to_string(qtd) + ", " + formatarValor(preco) +
                           ") adicionado. Total: " + formatarValor(operacoes->consultarTotal()) + ".");
    }
    else
    {
        registrarNoSistema(historicoSistema,
                           "Carrinho '" + carrinho->getCodigo() + "': adicao de '" + nome +
                           "' (qtd: " + to_string(qtd) + ") recusada.");
    }

    return true;
}

bool removerProduto(vector<unique_ptr<Carrinho>>& carrinhos,
                    vector<string>& historicoSistema)
{
    if (!verificarCarrinhosCadastrados(carrinhos, historicoSistema, "Remover produto"))
    {
        return true;
    }

    Carrinho* carrinho = nullptr;
    if (!solicitarCarrinho(carrinhos, historicoSistema, "Remover produto", carrinho))
    {
        return false;
    }

    if (carrinho == nullptr)
    {
        return true;
    }

    string nome;
    if (!lerTexto("Nome do produto a remover: ", nome))
    {
        return false;
    }

    IOperacoesCarrinho* operacoes = carrinho;
    bool sucesso = operacoes->removerItem(nome);

    if (sucesso)
    {
        registrarNoSistema(historicoSistema,
                           "Carrinho '" + carrinho->getCodigo() + "': produto '" + nome +
                           "' removido. Total: " + formatarValor(operacoes->consultarTotal()) + ".");
    }
    else
    {
        registrarNoSistema(historicoSistema,
                           "Carrinho '" + carrinho->getCodigo() + "': remocao de '" + nome +
                           "' recusada.");
    }

    return true;
}

bool consultarTotalCarrinho(vector<unique_ptr<Carrinho>>& carrinhos,
                            vector<string>& historicoSistema)
{
    if (!verificarCarrinhosCadastrados(carrinhos, historicoSistema, "Consultar total"))
    {
        return true;
    }

    Carrinho* carrinho = nullptr;
    if (!solicitarCarrinho(carrinhos, historicoSistema, "Consultar total", carrinho))
    {
        return false;
    }

    if (carrinho == nullptr)
    {
        return true;
    }

    const IOperacoesCarrinho* operacoes = carrinho;
    double total = operacoes->consultarTotal();

    cout << "Total atual do carrinho " << carrinho->getCodigo() << ": "
         << formatarValor(total) << "\n";

    carrinho->registrarOperacao("Consulta de total. Total atual: " + formatarValor(total) + ".");
    registrarNoSistema(historicoSistema,
                       "Carrinho '" + carrinho->getCodigo() + "': consulta de total (" +
                       formatarValor(total) + ").");

    return true;
}

bool aplicarDescontoCarrinho(vector<unique_ptr<Carrinho>>& carrinhos,
                             vector<string>& historicoSistema)
{
    if (!verificarCarrinhosCadastrados(carrinhos, historicoSistema, "Aplicar desconto"))
    {
        return true;
    }

    Carrinho* carrinho = nullptr;
    if (!solicitarCarrinho(carrinhos, historicoSistema, "Aplicar desconto", carrinho))
    {
        return false;
    }

    if (carrinho == nullptr)
    {
        return true;
    }

    IDesconto* desconto = dynamic_cast<IDesconto*>(carrinho);

    if (desconto == nullptr)
    {
        carrinho->registrarOperacao(
            "Aplicacao de desconto recusada: carrinho nao implementa IDesconto.");
        registrarNoSistema(historicoSistema,
                           "Carrinho '" + carrinho->getCodigo() +
                           "': desconto recusado (nao e Carrinho Premium).");
        cout << "Este carrinho nao possui desconto (nao implementa IDesconto).\n";
        return true;
    }

    double totalAntes = carrinho->consultarTotal();
    desconto->aplicarDesconto();
    double totalDepois = carrinho->consultarTotal();

    if (totalDepois < totalAntes)
    {
        registrarNoSistema(historicoSistema,
                           "Carrinho '" + carrinho->getCodigo() +
                           "': desconto aplicado. Total: " + formatarValor(totalAntes) +
                           " -> " + formatarValor(totalDepois) + ".");
    }
    else
    {
        registrarNoSistema(historicoSistema,
                           "Carrinho '" + carrinho->getCodigo() +
                           "': tentativa de desconto sem alteracao no total (" +
                           formatarValor(totalDepois) + ").");
    }

    return true;
}

bool exibirUmCarrinho(const vector<unique_ptr<Carrinho>>& carrinhos,
                      vector<string>& historicoSistema)
{
    if (!verificarCarrinhosCadastrados(carrinhos, historicoSistema, "Exibir carrinho"))
    {
        return true;
    }

    Carrinho* carrinho = nullptr;
    if (!solicitarCarrinho(carrinhos, historicoSistema, "Exibir carrinho", carrinho))
    {
        return false;
    }

    if (carrinho == nullptr)
    {
        return true;
    }

    const IOperacoesCarrinho* operacoes = carrinho;
    operacoes->exibirCarrinho();
    registrarNoSistema(historicoSistema,
                       "Carrinho '" + carrinho->getCodigo() + "': dados exibidos.");

    return true;
}

void listarCarrinhos(const vector<unique_ptr<Carrinho>>& carrinhos)
{
    if (carrinhos.empty())
    {
        cout << "\nNenhum carrinho cadastrado.\n";
        return;
    }

    cout << "\n============ CARRINHOS CADASTRADOS =============\n";

    for (size_t i = 0; i < carrinhos.size(); i++)
    {
        const IOperacoesCarrinho* operacoes = carrinhos[i].get();
        operacoes->exibirCarrinho();
    }
}

bool exibirHistoricoCarrinho(const vector<unique_ptr<Carrinho>>& carrinhos, vector<string>& historicoSistema)
{
    if (!verificarCarrinhosCadastrados(carrinhos, historicoSistema, "Exibir historico"))
    {
        return true;
    }

    Carrinho* carrinho = nullptr;
    if (!solicitarCarrinho(carrinhos, historicoSistema, "Exibir historico", carrinho))
    {
        return false;
    }

    if (carrinho == nullptr)
    {
        return true;
    }

    carrinho->exibirHistorico();
    return true;
}

void exibirHistoricoSistema(const vector<string>& historicoSistema)
{
    cout << "\n========= HISTORICO GERAL DO SISTEMA ===========\n";

    if (historicoSistema.empty())
    {
        cout << "Nenhuma operacao registrada no sistema.\n";
        return;
    }

    for (size_t i = 0; i < historicoSistema.size(); i++)
    {
        cout << i + 1 << ". " << historicoSistema[i] << "\n";
    }
}