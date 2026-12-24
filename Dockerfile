FROM debian:trixie

ENV DEBIAN_FRONTEND=noninteractive \
    VCPKG_ROOT=/opt/vcpkg \
    PATH="/opt/vcpkg:${PATH}"

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    ca-certificates \
    cmake \
    curl \
    git \
    ninja-build \
    pkg-config \
    python3 \
    tar \
    unzip \
    zip \
    # GLFW / X11 / Wayland dependencies
    libgl1-mesa-dev \
    libwayland-dev \
    libx11-dev \
    libxcursor-dev \
    libxext-dev \
    libxinerama-dev \
    libxi-dev \
    libxkbcommon-dev \
    libxrandr-dev \
    wayland-protocols \
    # Vulkan & headless software renderer (lavapipe) for tests
    libvulkan-dev \
    mesa-vulkan-drivers \
    vulkan-tools \
    # Common vcpkg port build tools
    autoconf \
    autoconf-archive \
    automake \
    bison \
    flex \
    libtool \
    && rm -rf /var/lib/apt/lists/*

# Bootstrap vcpkg
RUN git clone https://github.com/microsoft/vcpkg.git "${VCPKG_ROOT}" \
    && "${VCPKG_ROOT}/bootstrap-vcpkg.sh" -disableMetrics

WORKDIR /src/Vulcant
COPY . .

RUN cmake -B build -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_TOOLCHAIN_FILE="${VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" \
    -DBUILD_TESTS=ON \
    -DBUILD_TOOLKIT=ON \
    -DBUILD_EXAMPLES=ON \
    -DBUILD_GODOT_BINDINGS=OFF \
    && cmake --build build --parallel "$(nproc)"

CMD ["./build/Vulcant/VulcantTest"]
