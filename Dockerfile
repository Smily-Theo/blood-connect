FROM gcc:13-bookworm AS build
WORKDIR /app
COPY main.c .
RUN gcc -O2 -Wall main.c -o bloodconnect
FROM debian:bookworm-slim
WORKDIR /app
COPY --from=build /app/bloodconnect ./bloodconnect
COPY public ./public
COPY data ./data
ENV PORT=10000
EXPOSE 10000
CMD ["./bloodconnect"]
