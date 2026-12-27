FROM python:3.14-slim

COPY --from=ghcr.io/astral-sh/uv:latest /uv /uvx /bin/

WORKDIR /app

ENV UV_COMPILE_BYTECODE=1
ENV UV_LINK_MODE=copy
ENV VIRTUAL_ENV=/opt/venv
ENV PATH="/opt/venv/bin:$PATH"

RUN uv venv /opt/venv

COPY requirements.txt .
RUN uv pip install --python /opt/venv/bin/python -r requirements.txt

COPY . .

EXPOSE 8000

CMD ["python", "main.py"]
