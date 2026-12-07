```bash
g++ -std=c++17 -O3 -Wall -Wextra -fopenmp task_01.cpp -o task_01
./task_01
```

```bash
for source in task_*.cpp; do
    g++ -std=c++17 -O3 -Wall -Wextra -fopenmp "$source" \
        -o "bin/${source%.cpp}" || break
done
```

```bash
for program in bin/task_*; do
    echo "===== $program ====="
    "$program"
    echo
done
```