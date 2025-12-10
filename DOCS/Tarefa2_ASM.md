# Tarefa 2 – Versões em Assembly

## 2.1 Código ASM
- Aplicação `app/color_average_asm` criada com duas rotinas em `src/kernels.S`:
  1. `avg_sum_div3_asm`: calcula `(R+G+B)/3` usando `lbu` para cada canal, dois `add`, um `divu` com divisor em `t3=3` e grava o byte de saída. Ponteiros/contador avançam com `addi`.
  2. `avg_div_each_asm`: calcula `R/3 + G/3 + B/3` com três `divu` (um por canal) e duas somas antes do `sb`.
- Harness em `src/main.c` prepara um vetor de teste, chama as rotinas ASM e imprime resultados. Para testes no host, há implementações de fallback em C quando `__riscv` não está definido.

## 2.2 Ciclo estimado por imagem
- Divisões usam o mesmo divisor iterativo de `rtl/div.sv` (~34 ciclos cada, pipeline em hold).
- Contagem aproximada por pixel (instruções não-div assumidas como 1 ciclo):
  - `avg_sum_div3_asm`: 10 instruções simples + 1 `divu` ≈ **~44 ciclos/pixel**.
  - `avg_div_each_asm`: 10 instruções simples + 3 `divu` ≈ **~112 ciclos/pixel**.
- Exemplo para 640x480 (307 200 px): versão 1 ≈ 13,5 milhões de ciclos; versão 2 ≈ 34,4 milhões. O prólogo/printf é irrisório perto do laço.
- Trechos da listagem (`app/color_average_asm/color_average_asm.lst`):
  - Versão 1:
    ```asm
    290: lbu t0,0(a0)
    294: lbu t1,1(a0)
    298: lbu t2,2(a0)
    29c: add t0,t0,t1
    2a0: add t0,t0,t2
    2a4: divu t0,t0,t3   # divisor = 3
    2a8: sb  t0,0(a1)
    2ac: addi a0,a0,3
    2b0: addi a1,a1,1
    2b4: addi a2,a2,-1
    2b8: bnez a2,290
    ```
  - Versão 2:
    ```asm
    2c8: lbu t0,0(a0)
    2cc: lbu t1,1(a0)
    2d0: lbu t2,2(a0)
    2d4: divu t0,t0,t3   # R/3
    2d8: divu t1,t1,t3   # G/3
    2dc: add  t0,t0,t1
    2e0: divu t2,t2,t3   # B/3
    2e4: add  t0,t0,t2
    2e8: sb   t0,0(a1)
    2ec: addi a0,a0,3
    2f0: addi a1,a1,1
    2f4: addi a2,a2,-1
    2f8: bnez a2,2c8
    ```

## 2.3 Colocar no RS5 e validação
- Build: `cd app/color_average_asm && make CC=riscv64-unknown-elf-gcc OBJDUMP=riscv64-unknown-elf-objdump OBJCOPY=riscv64-unknown-elf-objcopy` gera `color_average_asm.bin` e `color_average_asm.lst`.
- Simulação no RS5: apontar `BIN_FILE` (param de `sim/RAM_mem.sv`) para `../app/color_average_asm/color_average_asm.bin` ou passar `-gBIN_FILE=...` ao simulador antes de rodar o testbench.
- Teste rápido no host (fallback em C): `Processamento ASM de 5 pixels` → versão 1 `[85 85 85 34 130]`, versão 2 `[85 85 85 33 129]`, confirmando consistência com as fórmulas.
