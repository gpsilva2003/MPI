# MPI

Este repositório apresenta os códigos-fonte utilizados no livro
*Programação Paralela e Distribuída com MPI, OpenMP e OpenACC*
(Casa do Código, 2022), além de um roteiro para preparar o ambiente
de execução.

Portal do livro e recursos educacionais:
<https://programacao-paralela-e-distribuida.github.io/>.

## Primeiro exemplo

Após a instalação do MPI, a partir do diretório raiz deste repositório,
compile e execute o exemplo [mpi_simples.c](src/mpi_simples.c):

```bash
mpicc -O2 -o mpi_simples src/mpi_simples.c
mpiexec -n 4 ./mpi_simples
```

O processo de ranque 0 recebe uma mensagem de cada um dos outros três
processos. A ordem de chegada das mensagens pode variar entre execuções.

## Preparação do ambiente de execução MPI

### Introdução

O MPI (*Message Passing Interface*) é um padrão de interface para a
programação paralela com troca de mensagens. Não é uma implementação
específica: diferentes bibliotecas implementam as rotinas e os tipos
definidos pelo padrão.

Entre as principais implementações estão:

- [Open MPI](https://www.open-mpi.org/): implementação de código aberto para
  sistemas de memória distribuída.
- [MPICH](https://www.mpich.org/): implementação de código aberto utilizada
  também como base para outras distribuições MPI.
- [MVAPICH](https://mvapich.cse.ohio-state.edu/): implementação voltada para
  computação de alto desempenho, com suporte a redes de baixa latência.
- [Intel MPI Library](https://www.intel.com/content/www/us/en/developer/tools/oneapi/mpi-library.html):
  implementação distribuída pela Intel.

O desempenho e a disponibilidade de recursos dependem da versão da
biblioteca, da plataforma, da rede de interconexão, do compilador e da
aplicação. Para os exemplos introdutórios, Open MPI ou MPICH são escolhas
adequadas. Em um cluster, recomenda-se utilizar a implementação e as
versões indicadas pela administração do sistema.

A especificação do padrão está disponível no [MPI Forum](https://www.mpi-forum.org/docs/).
O suporte efetivo a cada recurso deve ser verificado na documentação da
versão instalada.

### Instalação

Escolha **uma** implementação do MPI para compilar e executar os exemplos.
Não misture os comandos e as bibliotecas de implementações distintas.

#### Ubuntu, Debian e similares

Open MPI:

```bash
sudo apt update
sudo apt install build-essential openmpi-bin libopenmpi-dev
```

Ou, para MPICH:

```bash
sudo apt update
sudo apt install build-essential mpich libmpich-dev
```

A documentação pode ser instalada separadamente, quando disponível.
Para compilar programas Fortran, instale também um compilador Fortran
(por exemplo, `gfortran`).

#### Fedora e distribuições compatíveis

Open MPI:

```bash
sudo dnf install gcc openmpi openmpi-devel
```

Ou MPICH:

```bash
sudo dnf install gcc mpich mpich-devel
```

Em distribuições que disponibilizam as implementações por módulos, pode
ser necessário selecionar o módulo MPI antes de usar os comandos.
Consulte `module avail` e carregue o módulo correspondente à implementação
escolhida. Os nomes e a disponibilidade dos pacotes variam de acordo com
a versão da distribuição e os repositórios habilitados.

#### macOS

Instale o [Homebrew](https://brew.sh/) seguindo as instruções da página
oficial. Se forem solicitadas as ferramentas de linha de comando do Xcode,
siga a orientação do instalador.

Escolha uma das alternativas:

```bash
brew install open-mpi
```

ou

```bash
brew install mpich
```

As duas fórmulas podem entrar em conflito por disponibilizarem os mesmos
nomes de comandos. Não instale ambas para seguir este roteiro.
Verifique também se o Homebrew está no `PATH`, especialmente em Macs
com processadores Apple Silicon.

#### Windows

Para os exemplos em C, recomenda-se utilizar o WSL 2 (*Windows Subsystem
for Linux*) com uma distribuição Linux, como Ubuntu. Em uma instalação
compatível do Windows, abra o PowerShell como administrador e siga as
[instruções oficiais do WSL](https://learn.microsoft.com/pt-br/windows/wsl/install):

```powershell
wsl --install -d Ubuntu
```

Após concluir a instalação, abra o terminal Ubuntu e utilize os comandos
da seção Ubuntu/Debian. Alternativamente, para aplicações nativas do
Windows, pode-se utilizar o [Microsoft MPI](https://learn.microsoft.com/en-us/message-passing-interface/microsoft-mpi),
com seu ambiente de desenvolvimento apropriado.

### Compilação e execução local

Verifique se os comandos estão disponíveis:

```bash
command -v mpicc
command -v mpiexec
mpiexec --version
```

O comando `mpicc` é um *wrapper* que chama o compilador C com as opções
necessárias à utilização da biblioteca MPI. Compile e execute o exemplo
no mesmo ambiente MPI:

```bash
mpicc -O2 -o prog prog.c
mpiexec -n 4 ./prog
```

O parâmetro `-n` indica o número de processos MPI que serão iniciados.
Para Fortran, quando houver suporte instalado, utilize `mpifort`:

```bash
mpifort -O2 -o prog prog.f90
```

Não é necessária configuração de SSH para executar vários processos MPI
em uma única máquina.

### Configurando o SSH

Esta etapa é necessária apenas em ambientes de múltiplas máquinas que
utilizam SSH para iniciar os processos MPI. Em clusters com gerenciadores
de recursos, como Slurm, siga as orientações do administrador; normalmente
não é necessário configurar o SSH para cada exercício.

Para um pequeno ambiente de duas máquinas, `maquina1` e `maquina2`,
é possível configurar autenticação por chave pública, desde que haja
autorização para acesso às duas máquinas e o servidor SSH esteja ativo.

Na máquina 1, gere um par de chaves próprias para o laboratório,
sem sobrescrever chaves existentes:

```bash
ssh-keygen -t ed25519 -f ~/.ssh/id_ed25519_mpi -C "mpi-laboratorio"
ssh-copy-id -i ~/.ssh/id_ed25519_mpi.pub gabriel@maquina2
```

Se `ssh-copy-id` não estiver disponível, instale a chave **pública**
no arquivo `~/.ssh/authorized_keys` da máquina remota, conforme a
documentação do OpenSSH.

O arquivo sem a extensão `.pub` é a chave privada e deve permanecer na
máquina onde foi gerado. Não a copie para outros nós. Caso a chave esteja
protegida por frase secreta, utilize o agente SSH ou o mecanismo autorizado
no ambiente.

Para que o SSH selecione essa chave, pode-se acrescentar ao arquivo
`~/.ssh/config` na máquina 1:

```sshconfig
Host maquina2
    User gabriel
    IdentityFile ~/.ssh/id_ed25519_mpi
```

Teste primeiro uma conexão normal, verificando a identidade da máquina
remota. Em seguida, verifique se a conexão pode ocorrer sem interação:

```bash
ssh -o BatchMode=yes maquina2 hostname
```

Alguns lançadores MPI precisam estabelecer conexões também entre nós.
Se necessário, repita o procedimento nos demais nós, gerando chaves
independentes e distribuindo apenas suas chaves públicas. Verifique a
conectividade nos sentidos exigidos pela implementação.

Referências:
[OpenSSH](https://man.openbsd.org/ssh) e
[Open MPI: lançamento por SSH](https://docs.open-mpi.org/en/v5.0.x/launching-apps/ssh.html).

### Executando um programa em múltiplas máquinas

Em um ambiente não gerenciado, o executável e as bibliotecas utilizadas
devem estar acessíveis em todos os nós (por exemplo, em um sistema de
arquivos compartilhado). Verifique também se os nomes das máquinas são
resolvidos corretamente.

**Open MPI:** crie um arquivo `hosts-openmpi`:

```text
maquina1 slots=2
maquina2 slots=2
```

```bash
mpiexec --hostfile hosts-openmpi -n 4 ./prog
```

O campo `slots` especifica a quantidade de posições disponíveis para
processos MPI naquele nó. A distribuição e a afinidade também dependem
das opções de mapeamento e vinculação.

**MPICH (Hydra):** crie um arquivo `hosts-mpich`:

```text
maquina1:2
maquina2:2
```

```bash
mpiexec -f hosts-mpich -n 4 ./prog
```

A sintaxe do arquivo e as opções do lançador não são padronizadas pelo
MPI. Consulte a documentação da implementação:
[Open MPI](https://docs.open-mpi.org/en/v5.0.x/launching-apps/scheduling.html)
e [MPICH](https://www.mpich.org/documentation/guides/).

### Gerenciadores de recursos

Em clusters gerenciados, solicite os recursos ao escalonador e utilize
o procedimento de execução MPI recomendado pelo centro de computação.
O gerenciador pode fornecer a lista dos nós e a quantidade de processos.

Por exemplo, em um cluster com Slurm e integração MPI/PMI ou PMIx
compatível com `srun`, um script simples para quatro processos em dois
nós é:

```bash
#!/bin/bash
#SBATCH --job-name=exemplo_mpi
#SBATCH --nodes=2
#SBATCH --ntasks=4
#SBATCH --ntasks-per-node=2
#SBATCH --time=00:05:00

srun ./prog
```

Submeta o script com `sbatch exemplo.slurm`. Podem ser necessários
parâmetros adicionais, como partição, conta, módulo MPI ou opção
`--mpi`, específicos do cluster. Em algumas instalações, a orientação
é utilizar `mpirun` dentro da alocação, em vez de `srun`.
Consulte o [guia do Slurm](https://slurm.schedmd.com/quickstart.html).

Para instalações PBS Professional/OpenPBS, um exemplo de solicitação
correspondente, sujeito à configuração do cluster, é:

```bash
#!/bin/bash
#PBS -N exemplo_mpi
#PBS -l select=2:ncpus=2:mpiprocs=2
#PBS -l walltime=00:05:00
#PBS -j oe

cd "$PBS_O_WORKDIR" || exit 1
mpiexec -n 4 ./prog
```

Submeta com `qsub exemplo.pbs`. Este exemplo pressupõe uma instalação
MPI integrada ao PBS. Dependendo do ambiente, pode ser necessário
utilizar o arquivo `PBS_NODEFILE` explicitamente. As opções de
solicitação de recursos diferem entre PBS Professional/OpenPBS e
implementações como Torque: consulte as instruções do seu cluster.
