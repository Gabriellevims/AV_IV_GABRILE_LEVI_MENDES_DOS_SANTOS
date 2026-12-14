# Sistema de Carrinho de Compras (POO em C++)

**Aluno:** Gabriel Levi Mendes dos Santos

## Arquivos do Projeto
* `Carrinho.h`: Declaração das interfaces (`IOperacoesCarrinho` e `IDesconto`), das classes (`Carrinho`, `CarrinhoComum` e `CarrinhoPremium`) e das funções auxiliares do sistema.
* `Carrinho.cpp`: Implementação dos métodos das classes, validações de entrada e regras de negócio.
* `main.cpp`: Programa principal com o menu interativo.

## Como Compilar e Executar

Para compilar o projeto via terminal, utilize o comando:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -o carrinho main.cpp Carrinho.cpp
```

Para executar:

```bash
./carrinho
```
