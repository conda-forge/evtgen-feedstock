#!/usr/bin/env bash
set -euxo pipefail

cmake -S . -B build -G Ninja \
    ${CMAKE_ARGS} \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_LIBDIR=lib \
    -DCMAKE_INSTALL_PREFIX="${PREFIX}" \
    -DEVTGEN_HEPMC3=ON \
    -DEVTGEN_PYTHIA=ON \
    -DEVTGEN_PHOTOS=ON \
    -DEVTGEN_TAUOLA=ON

cmake --build build --parallel "${CPU_COUNT}"
cmake --install build

mkdir -p "${PREFIX}/etc/conda/env_vars.d"
cat > "${PREFIX}/etc/conda/env_vars.d/evtgen.json" <<EOF
{"EVTGEN_ROOT": "${PREFIX}/share/EvtGen"}
EOF
