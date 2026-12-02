import hashlib
import os
import socket
import struct
import subprocess
import time

SERVER_BIN = "./vcalc_server"
CONF_FILE = "vcalc.conf"
SRV_LOG = "func_test_server.log"
REPORT_FILE = "func_test_report.txt"
PORT = 33344
USER = "user"
PASS = "P@ssW0rd"


def run_cmd(args):
    proc = subprocess.run(args, capture_output=True, text=True)
    return proc.returncode, proc.stdout, proc.stderr


def connect_client():
    sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    sock.settimeout(3.0)
    sock.connect(("127.0.0.1", PORT))
    return sock


def auth_client(sock, login, password):
    sock.sendall(login.encode())
    resp = sock.recv(64).decode().strip()
    if resp == "ERR":
        return False, "", "ERR"
    salt = resp
    digest = hashlib.sha256((salt + password).encode()).hexdigest().upper()
    sock.sendall(digest.encode())
    status = sock.recv(64).decode().strip()
    return status == "OK", salt, status


def send_vectors(sock, vectors):
    sock.sendall(struct.pack("<I", len(vectors)))
    results = []
    for vec in vectors:
        payload = struct.pack("<I", len(vec)) + struct.pack(f"<{len(vec)}I", *vec)
        sock.sendall(payload)
        cnt = struct.unpack("<I", sock.recv(4))[0]
        val = struct.unpack("<i", sock.recv(4))[0]
        results.append((cnt, val))
    return results


def main():
    lines = []

    rc, out, err = run_cmd([SERVER_BIN, "-h"])
    lines.append(f"=== Тест 1.1: Справка -h ===\nExit code: {rc}\n{out}{err}".rstrip())

    rc, out, err = run_cmd([SERVER_BIN, "--bad-flag"])
    lines.append(f"=== Тест 1.2: Неизвестный параметр ===\nExit code: {rc}\n{out}{err}".rstrip())

    missing_log = "func_test_missing.log"
    if os.path.exists(missing_log):
        os.remove(missing_log)
    rc, out, err = run_cmd([SERVER_BIN, "-c", "missing.conf", "-l", missing_log])
    log_content = ""
    if os.path.exists(missing_log):
        with open(missing_log, encoding="utf-8") as f:
            log_content = f.read().strip()
        os.remove(missing_log)
    lines.append(
        f"=== Тест 1.3: Отсутствующий файл БД ===\nExit code: {rc}\n{out}{err}\nЛог: {log_content}".rstrip()
    )

    if os.path.exists(SRV_LOG):
        os.remove(SRV_LOG)

    server = subprocess.Popen(
        [SERVER_BIN, "-c", CONF_FILE, "-l", SRV_LOG, "-p", str(PORT)],
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
    )
    time.sleep(0.4)

    try:
        s = connect_client()
        s.sendall(b"unknown_user")
        r21 = s.recv(64).decode().strip()
        s.close()
        lines.append(f"=== Тест 2.1: Неизвестный логин ===\nОтвет: {r21}")

        s = connect_client()
        ok22, salt22, status22 = auth_client(s, USER, "WrongPass123")
        s.close()
        lines.append(
            f"=== Тест 2.2: Неверный пароль ===\nСоль: {salt22}\nУспех: {ok22}\nОтвет: {status22}"
        )

        s = connect_client()
        ok23, salt23, status23 = auth_client(s, USER, PASS)
        s.close()
        lines.append(
            f"=== Тест 2.3: Успешная аутентификация ===\nСоль: {salt23}\nУспех: {ok23}\nОтвет: {status23}"
        )

        s = connect_client()
        ok31, _, _ = auth_client(s, USER, PASS)
        res31 = send_vectors(s, [[1, 2, 3, 4], [5, 0, 7]]) if ok31 else []
        s.close()
        lines.append(f"=== Тест 3.1: Произведение векторов ===\nАутентификация: {ok31}\nРезультаты: {res31}")

        s = connect_client()
        ok32, _, _ = auth_client(s, USER, PASS)
        res32 = send_vectors(s, [[2147483647, 2]]) if ok32 else []
        s.close()
        lines.append(f"=== Тест 3.2: Переполнение вверх ===\nАутентификация: {ok32}\nРезультаты: {res32}")

        s1 = connect_client()
        s1.sendall(USER.encode())
        s1.close()

        s2 = connect_client()
        ok33, _, status33 = auth_client(s2, USER, PASS)
        res33 = send_vectors(s2, [[9]]) if ok33 else []
        s2.close()
        lines.append(
            f"=== Тест 3.3: Устойчивость после обрыва ===\nОтвет 2-му клиенту: {status33}\nРезультаты: {res33}"
        )
    finally:
        server.terminate()
        server.wait(timeout=3)

    if os.path.exists(SRV_LOG):
        with open(SRV_LOG, encoding="utf-8") as f:
            lines.append("=== Журнал сервера ===\n" + f.read().strip())

    report = "\n\n".join(lines) + "\n"
    with open(REPORT_FILE, "w", encoding="utf-8") as f:
        f.write(report)
    print(report)


if __name__ == "__main__":
    main()
