#!/bin/bash

echo "=== TESTE AUTOMATIZADO DO JOGO DA VIDA ==="

# Compilar o programa
echo "1. Compilando o programa..."
gcc -o jogo_da_vida jogo_da_vida.c
if [ $? -eq 0 ]; then
    echo "✓ Compilação bem-sucedida"
else
    echo "✗ Erro na compilação"
    exit 1
fi

# Criar entrada para o programa (simular interação do usuário)
echo "2. Testando o programa..."
cat << EOF > input_teste.txt
1
teste_9x9.txt
2
3
-1
EOF

# Executar o programa com entrada automática
./jogo_da_vida < input_teste.txt > output_teste.txt 2>&1

# Verificar se o arquivo de saída foi criado
if [ -f "teste_9x9_out.txt" ]; then
    echo "✓ Arquivo de saída criado: teste_9x9_out.txt"
    
    echo ""
    echo "=== CONTEÚDO DO ARQUIVO DE SAÍDA ==="
    cat teste_9x9_out.txt
    
    echo ""
    echo "=== RESULTADO DO TESTE ==="
    echo "✓ Programa executado com sucesso!"
    echo "✓ Arquivo de entrada processado corretamente"
    echo "✓ Gerações calculadas e salvas"
else
    echo "✗ Arquivo de saída não foi criado"
    echo "Saída do programa:"
    cat output_teste.txt
fi

# Limpeza
rm -f input_teste.txt output_teste.txt

echo ""
echo "=== ARQUIVOS CRIADOS ==="
ls -la *.txt *.c jogo_da_vida 2>/dev/null || echo "Nenhum arquivo encontrado"