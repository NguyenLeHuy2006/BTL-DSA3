# BTL3 HỆ THỐNG GỢI Ý ÂM NHẠC CHO BotKify SỬ DỤNG ĐỒ THỊ

## Bước 1 chạy docker

## Bước 2 Build và Run

```sh
// BUILD CODE C++
g++ -std=c++17 -o main -I. -Isrc main.cpp src/MusicGraph.cpp tests/*.cpp

// BUILD CHECK MEMORY
g++ -std=c++17 -fsanitize=address -fno-omit-frame-pointer -g -O0 -Wall -Wextra -I. -Isrc main.cpp src/MusicGraph.cpp tests/*.cpp -o main

// RUN ALL TESTCASE
./main

// RUN 1 TESTCASE
./main --test-case="Insert into empty tree"
```

---
