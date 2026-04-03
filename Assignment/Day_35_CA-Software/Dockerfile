FROM gcc:13

WORKDIR /app

COPY src/ src/

RUN mkdir -p bin && \
    g++ src/server.cpp -pthread -o bin/server && \
    g++ src/client.cpp -pthread -o bin/client

EXPOSE 4003

CMD ["./bin/server"]