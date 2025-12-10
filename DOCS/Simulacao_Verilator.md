# Simulações em Verilator (C e ASM)

Relato das simulações HDL via Verilator para as duas versões das médias RGB. Testbench do RS5 espera o binário em `app/riscv-tests/test.bin`.

## Preparação
- Atualizar submódulo: `git submodule update --init --recursive` (RingBuffer).
- Compilar binários:
  - C: `cd app/color_average && make CC=riscv64-unknown-elf-gcc OBJDUMP=riscv64-unknown-elf-objdump OBJCOPY=riscv64-unknown-elf-objcopy`
  - ASM: `cd app/color_average_asm && make CC=riscv64-unknown-elf-gcc OBJDUMP=riscv64-unknown-elf-objdump OBJCOPY=riscv64-unknown-elf-objcopy`
- Copiar o binário desejado para o caminho esperado pelo testbench:
  - `cp app/color_average/color_average.bin app/riscv-tests/test.bin`
  - ou `cp app/color_average_asm/color_average_asm.bin app/riscv-tests/test.bin`

## Execução
- Rodar simulação: `cd sim && make clean && make run`
- Saída textual é capturada em `sim/results/Output.txt` (também espelhada no console).

## Resultados observados
- Versão C (`color_average.bin`):
  ```
  Processamento de zu pixels        # newlib não suporta %zu; valor real: 5
  1) (R+G+B)/3: 85 85 85 34 130
  2) R/3 + G/3 + B/3: 85 85 85 33 129
  ```
- Versão ASM (`color_average_asm.bin`):
  ```
  Processamento ASM de zu pixels    # mesmo ponto sobre %zu; valor real: 5
  ASM 1) (R+G+B)/3: 85 85 85 34 130
  ASM 2) R/3 + G/3 + B/3: 85 85 85 33 129
  ```

## Observações
- O formato `%zu` na newlib usada pelo RS5 imprime “zu”; para evitar, trocar por `%u` e converter o valor para `unsigned int` nos `printf` das aplicações, se desejado.
- Após a simulação, `test.bin` foi removido para manter a árvore limpa; reponha o binário antes de cada nova simulação.
