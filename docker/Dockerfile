FROM python:3.12-slim-bookworm

RUN pip install --no-cache-dir -U platformio

WORKDIR /workspace

COPY platformio.ini ./
COPY src ./src
COPY include ./include
COPY lib ./lib
COPY test ./test

RUN pio pkg install -g -p espressif32 && pio run

CMD ["pio", "run"]
