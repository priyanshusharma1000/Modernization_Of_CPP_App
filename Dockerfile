# -------- BUILD STAGE --------
FROM ubuntu:22.04 AS builder

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake           \
    libgtest-dev \
    && rm -rf /var/lib/apt/lists/*
    
RUN cd /usr/src/gtest \
    && cmake . \
    && make -j$(nproc) \
    && cp lib/*.a /usr/lib


WORKDIR /app
COPY . .

RUN rm -rf build \
    && cmake -S . -B build \
    && cmake --build build \
    && cd build \
    && ctest --output-on-failure


# -------- RUNTIME STAGE --------
FROM ubuntu:22.04

RUN apt-get update && apt-get install -y \
    libstdc++6 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY --from=builder /app/build/legacy_service .

CMD ["./legacy_service"]









#single stage build
# FROM ubuntu:22.04

# RUN apt-get update && apt-get install -y \
#     build-essential \
#     cmake \
#     libgtest-dev \
#     libstdc++6 \
#     && rm -rf /var/lib/apt/lists/*

# # Build gtest manually
# RUN cd /usr/src/gtest \
#     && cmake . \
#     && make -j$(nproc) \
#     && cp lib/*.a /usr/lib

# WORKDIR /app
# COPY . .

# RUN rm -rf build \
#     && cmake -S . -B build \
#     && cmake --build build \
#     && cd build \
#     && ctest --output-on-failure
    

# CMD ["./build/legacy_service"]




# # -------- Single Stage Build (Oracle Linux 9) --------
# FROM oraclelinux:9

# # Enable required repositories
# RUN dnf -y install oraclelinux-release-el9 && \
#     dnf config-manager --set-enabled ol9_codeready_builder && \
#     dnf -y update

# # Install build tools
# RUN dnf -y install \
#         gcc \
#         gcc-c++ \
#         make \
#         cmake \
#         gtest-devel \
#         libstdc++ \
#     && dnf clean all

# # Build gtest manually (if needed)
# RUN cd /usr/src/gtest && \
#     cmake . && \
#     make -j$(nproc) && \
#     cp lib/*.a /usr/lib64

# WORKDIR /app
# COPY . .

# RUN rm -rf build && \
#     cmake -S . -B build && \
#     cmake --build build && \
#     cd build && \
#     ctest --output-on-failure

# CMD ["./build/legacy_service"]


