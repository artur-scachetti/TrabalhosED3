As seguintes restrições têm que ser garantidas no desenvolvimento do trabalho.
[1] O arquivo de dados deve ser gravado em disco no modo binário. O modo texto
não pode ser usado.
[2] Os dados do registro descrevem os nomes dos campos, os quais não podem ser
alterados. Ademais, todos os campos devem estar presentes na implementação, e nenhum campo adicional pode ser incluído. O tamanho e a ordem de cada campo deve
obrigatoriamente seguir a especificação.
[3] Deve haver a manipulação de valores nulos, conforme as instruções definidas.
[4] Não é necessário realizar o tratamento de truncamento de dados.
[5] Devem ser exibidos avisos ou mensagens de erro de acordo com a especificação de
cada funcionalidade.
[6] Os dados devem ser obrigatoriamente escritos campo a campo. Ou seja, não é
possível escrever os dados registro a registro. Essa restrição refere-se à entrada/saída,
ou seja, à forma como os dados são escritos no arquivo.
[7] O(s) aluno(s) que desenvolveu(desenvolveram) o trabalho prático deve(m) constar
como comentário no início do código (i.e. NUSP e nome do aluno). Para trabalhos
desenvolvidos por mais do que um aluno, não será atribuída nota ao aluno cujos dados
não constarem no código fonte.
[8] Todo código fonte deve ser documentado. A documentação interna inclui, dentre
outros, a documentação de procedimentos, de funções, de variáveis, de partes do
código fonte que realizam tarefas específicas. Ou seja, o código fonte deve ser
documentado tanto em nível de rotinas quanto em nível de variáveis e blocos
funcionais.
[9] A implementação deve ser realizada usando a linguagem de programação C. As
funções das bibliotecas <stdio.h> devem ser utilizadas para operações relacionadas à
escrita e leitura dos arquivos. A implementação não pode ser feita em qualquer outra
linguagem de programação. O programa executará no [run.codes].