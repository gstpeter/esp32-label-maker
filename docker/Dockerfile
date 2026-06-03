FROM ghcr.io/platformio/platformio-core:latest

WORKDIR /workspace

COPY platformio.ini ./
COPY src ./src
COPY include ./include
COPY lib ./lib
COPY test ./test

RUN pio pkg install -g -p espressif32 && pio run

CMD ["pio", "run"]
