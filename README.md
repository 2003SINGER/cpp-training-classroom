# C++ 程序设计实验

从老师提供的 cpp-training-start.zip 起始工程开始。

构建并运行测试：

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

如果使用 CMake 4，配置命令改为：

```bash
cmake -S . -B build -DCMAKE_POLICY_VERSION_MINIMUM=3.5
```
