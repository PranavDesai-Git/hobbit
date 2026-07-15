#!/bin/bash
GEN_DB=false

for arg in "$@"; do
    if [ "$arg" = "-cc" ]; then
        GEN_DB=true
        break
    fi
done

if [ "$GEN_DB" = true ]; then
    if command -v compiledb &> /dev/null; then
        echo "Generating compile_commands.json..."
        compiledb -- make
    else
        echo "Warning: 'compiledb' tool not found. Running normal make."
        make
    fi
else
    make
fi

if [ $? -eq 0 ]; then
    echo -e "\n--- Running Program ---"
    ./hobbit
fi
