# Tarefa 1 – Operação de divisão no RS5

## Pergunta
Verificar se o núcleo RS5 possui suporte a instruções de divisão.

## Evidências encontradas
- `rtl/decode.sv`: decodifica `DIV`, `DIVU`, `REM`, `REMU` quando `MULEXT == MUL_M` (padrão). Com `MULEXT` desligado, as operações são marcadas como inválidas.
- `rtl/execute.sv`: bloco `gen_div_on` ativa a divisão quando `MULEXT == MUL_M`, define `enable_div`, `signed_div` e instância o módulo `div`. O resultado de `DIV/DIVU` é roteado para o `result` da ALU; `hold_div` sinaliza bolhas durante o cálculo.
- `rtl/div.sv`: módulo de divisão inteira iterativa (32 bits), com suporte a sinal, tratamento de divisão por zero/um e overflow. Expõe `hold_o` enquanto a divisão está em progresso.
- `rtl/CSRBank.sv`: counters de desempenho incluem eventos `DIV`, `DIVU`, `REM`, `REMU`, confirmando que as instruções são monitoradas como operações válidas.
- Vetorial: `rtl/vector/vectorALU.sv` e `rtl/vector/vectorLane.sv` implementam `VDIV/VDIVU/VREM/VREMU` quando `V_DIV_ON` está habilitado (padrão ligado nas configurações vetoriais).
- Configuração: `rtl/RS5.sv` define `parameter mul_e MULEXT = MUL_M;` (ativado por padrão) e propaga para `decode` e `execute`. `proto/RS5_FPGA_Platform*.sv` e `sim/testbench.sv` também usam `MULEXT = MUL_M`.

## Conclusão
O RS5 implementa instruções de divisão inteira (assinada e não assinada) e resto, desde que o parâmetro `MULEXT` permaneça em `MUL_M` (valor padrão). Há suporte equivalente para o conjunto vetorial (`VDIV/VDIVU/VREM/VREMU`) quando a execução vetorial está habilitada. Não há necessidade de adicionar hardware extra para divisão: o módulo já existe e é instanciado na unidade de execução.
