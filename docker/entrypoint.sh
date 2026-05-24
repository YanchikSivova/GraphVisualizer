#!/bin/sh
set -eu

APP=/opt/graphvisualizer/bin/GraphVisualizer

if [ -z "${XDG_RUNTIME_DIR:-}" ]; then
    export XDG_RUNTIME_DIR=/tmp/runtime-root
    mkdir -p "$XDG_RUNTIME_DIR"
    chmod 700 "$XDG_RUNTIME_DIR"
fi

if [ "$#" -eq 0 ]; then
    cat > /tmp/sample_matrix.txt <<'EOF'
0 1 0 1
1 0 1 0
0 1 0 1
1 0 1 0
EOF
    exec "$APP" --render /tmp/sample_matrix.txt --size 4 --output /tmp/graph.svg
fi

exec "$APP" "$@"
