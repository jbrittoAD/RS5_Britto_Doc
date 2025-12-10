# Tarefa 3 – Versões em C

## 3.1 Código C
- Aplicação adicionada em `app/color_average` com as duas abordagens de média:
  1. `avg_sum_div3`: calcula `(R+G+B)/3` usando acumulador de 16 bits para evitar overflow.
  2. `avg_div_each`: calcula `R/3 + G/3 + B/3`, acumulando os resultados truncados de cada canal.
- Funções `apply_sum_div3` e `apply_div_each` percorrem o buffer RGB e escrevem o valor de cinza em vetores separados.
- Validação rápida no host (clang): `Processamento de 5 pixels` → versão 1 `[85 85 85 34 130]`, versão 2 `[85 85 85 33 129]`, evidenciando a diferença de arredondamento.

## 3.2 Compilação e ASM gerado
- Build usado: `cd app/color_average && make CC=riscv64-unknown-elf-gcc OBJDUMP=riscv64-unknown-elf-objdump OBJCOPY=riscv64-unknown-elf-objcopy` (prefixo `riscv64-unknown-elf` inclui os headers/newlib nesta máquina).
- Artefatos: `color_average.bin`, `color_average.lst` (listagem ASM gerada via `objdump -S`).
- Trechos relevantes da listagem (`color_average.lst`):
  - Versão 1 – laço com uma única divisão por pixel (divisor já em `a6 = 3`):
    ```asm
    c0: lbu a7,1(a3)
    c4: lbu a5,0(a3)
    ...
    e8: divu a5,a5,a6    # (R+G+B)/3
    ec: sb   a5,0(a0)
    f0: bne  a2,a1,c0
    ```
  - Versão 2 – laço com três divisões por pixel (divisor em `a2 = 3`):
    ```asm
    104: lbu a5,0(a4)
    108: lbu a3,1(a4)
    10c: add a6,s0,a1
    110: divu a5,a5,a2   # R/3
    ...
    124: lbu a3,-1(a4)   # B
    128: divu a3,a3,a2   # B/3
    12c: add a5,a5,a3
    130: sb  a5,0(a6)
    134: bne a1,a0,104
    ```
- O compilador inlining evitou chamadas extras; cada laço traduz diretamente as fórmulas propostas.

## 3.3 Estimativa de ciclos (por pixel)
- A divisão inteira usa `rtl/div.sv`, iterativa de 32 bits, com `hold_o` ativo durante o cálculo ⇒ ~34 ciclos por `div/divu` (inicialização + 32 iterações + término).
- Aproximação considerando demais instruções com 1 ciclo e sem stalls de memória:
  - Versão 1 `(R+G+B)/3`: ~11 instruções simples + 1 divisão ≈ **~45 ciclos/pixel**.
  - Versão 2 `R/3+G/3+B/3`: ~13 instruções simples + 3 divisões ≈ **~115 ciclos/pixel**.
- Para uma imagem 640x480 (307 200 pixels): versão 1 ≈ 13,8 milhões de ciclos; versão 2 ≈ 35,3 milhões de ciclos (overhead de prólogo/printf é desprezível frente ao laço).
- Observações: não considerados stalls de memória/branch, mas o gargalo dominante é o número de divisões (pipeline fica em hold enquanto cada `divu` finaliza).

## 3.4 Colocar no RS5
- Código-fonte: `app/color_average/src/color_average.c`; binário gerado: `app/color_average/color_average.bin`.
- Para simular no RS5: definir o parâmetro `BIN_FILE` de `sim/RAM_mem.sv` para `../app/color_average/color_average.bin` (ou passar `-gBIN_FILE=../app/color_average/color_average.bin` ao simulador). Em seguida, rodar a simulação padrão (`sim/sim.do`, `sim.xrun`, Verilator etc.).
- Para recompilar: `cd app/color_average && make` (ajuste `CC/OBJDUMP/OBJCOPY` se o prefixo do toolchain diferir). Limpeza: `make clean` na mesma pasta.
