FROM ubuntu:24.04 AS build

ENV DEBIAN_FRONTEND=noninteractive
ENV QT_QPA_PLATFORM=offscreen

RUN printf 'Acquire::Retries "5";\nAcquire::http::Pipeline-Depth "0";\n' > /etc/apt/apt.conf.d/99-retries \
    && apt-get update \
    && apt-get install -y --no-install-recommends \
        build-essential \
        ca-certificates \
        cmake \
        ninja-build \
        qt6-base-dev \
        qt6-base-dev-tools \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY . .

RUN cmake -S . -B /tmp/graphvisualizer-build \
        -G Ninja \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_INSTALL_PREFIX=/opt/graphvisualizer
RUN cmake --build /tmp/graphvisualizer-build
RUN ctest --test-dir /tmp/graphvisualizer-build --output-on-failure
RUN cmake --install /tmp/graphvisualizer-build

FROM ubuntu:24.04 AS runtime

ENV DEBIAN_FRONTEND=noninteractive
ENV QT_QPA_PLATFORM=offscreen

RUN printf 'Acquire::Retries "5";\nAcquire::http::Pipeline-Depth "0";\n' > /etc/apt/apt.conf.d/99-retries \
    && apt-get update \
    && apt-get install -y --no-install-recommends \
        libgl1 \
        libqt6widgets6 \
        libxkbcommon0 \
        libxcb-cursor0 \
        qt6-qpa-plugins \
    && rm -rf /var/lib/apt/lists/*

COPY --from=build /opt/graphvisualizer /opt/graphvisualizer
COPY docker/entrypoint.sh /usr/local/bin/graphvisualizer-entrypoint

RUN sed -i 's/\r$//' /usr/local/bin/graphvisualizer-entrypoint \
    && chmod +x /usr/local/bin/graphvisualizer-entrypoint

WORKDIR /work
ENTRYPOINT ["/usr/local/bin/graphvisualizer-entrypoint"]
CMD []
