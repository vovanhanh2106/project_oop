# Hướng dẫn chạy dự án
Khi mới clone code về cài cmake trong extension và sau đó mở terminal và chạy:
```bash
cmake --build build
```

Nếu muốn xài chức năng tìm kiếm thông tin hay chạy test muốn đạt 100% thì nên cài docker và ở trong terminal chạy lệnh sau:
```bash
cd searxng
docker compose up -d
```

Tắt docker nếu ko muốn sử dụng:
```bash
docker compose down
```

Từ thư mục gốc chạy để sử dụng AIAgent (đã tải gemma3:4b về):
```bash
./build/AIAgent.exe
```
Khi chạy lệnh trên, mặc định chạy local trên máy của mình, còn nếu muốn chạy remote thì:
```bash
$env:AGENT_MODE = "remote"
$env:AGENT_REMOTE_URL = "URL_NGROK_HOAC_COLAB_CUA_BAN"
$env:AGENT_API_TOKEN = "TOKEN_CUA_BAN"
```
AGENT_REMOTE_URL: URL public từ ngrok/Colab. 
AGENT_API_TOKEN: token phải trùng với token trên server Colab.
Sau đó mới chạy ./build/AIAgent.exe


Muốn chạy test:
./build/<Tên test>.exe