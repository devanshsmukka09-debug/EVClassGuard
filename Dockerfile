FROM ubuntu:26.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    python3 \
    python3-venv \
    python3-pip \
    build-essential \
    cmake \
    ninja-build \
    llvm-21 \
    llvm-21-dev \
    clang-21 \
    ca-certificates \
    && rm -rf /var/lib/apt/lists/*

RUN ln -s /usr/bin/clang++-21 /usr/local/bin/clang++ && \
    ln -s /usr/bin/opt-21 /usr/local/bin/opt

WORKDIR /app

COPY . .

RUN cmake -S llvm-pass -B build \
    -DLLVM_DIR=/usr/lib/llvm-21/lib/cmake/llvm \
    -DCMAKE_BUILD_TYPE=Release && \
    cmake --build build --parallel 2

RUN python3 -m venv /opt/venv
ENV PATH="/opt/venv/bin:$PATH"

RUN pip install --no-cache-dir -r requirements.txt

EXPOSE 80

CMD ["sh", "-c", "gunicorn --bind 0.0.0.0:${PORT:-80} --workers 1 --threads 4 --timeout 60 backend.app:app"]
