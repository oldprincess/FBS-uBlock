# FBS-uBlock：灵活的 uBlock 算法比特切片优化方法

本仓库为论文 [FBS-uBlock](https://jos.org.cn/jos/article/abstract/7316) 的参考实现，录用于《软件学报》。

```bibtex
@Article{20254827,
  title   = {FBS-uBlock: 灵活的uBlock算法比特切片优化方法},
  author  = {龚子睿,郭华,陈晨,张宇轩,陈俊鑫,关振宇},
  journal = {软件学报},
  volume  = {36},
  number  = {10},
  pages   = {4827},
  numpages= {19.0000},
  year    = {2025},
  month   = {10},
  doi     = {10.13328/j.cnki.jos.007316},
  publisher = {科学出版社}
}
```

## 内容说明

- `src/ublock_gong25.{h,cpp}`：uBlock 分组密码的实现，包含 **uBlock-128/128**、**uBlock-128/256**、**uBlock-256/256**，采用比特切片与 SIMD（AVX2）加速。
- `src/test.cpp`：与已知测试向量对照的 **正确性** 自测（单分组、ECB 多块、百万轮迭代向量等）。
- `src/speed.cpp`：**速度** 测试：每次迭代计时范围为 **密钥拓展 + ECB 整段加/解密**，处理数据量为 **16384 字节**，输出单位为 **Mbps**（二进制兆比特每秒：**1 Kibit/s = 2^10 bit/s**，**1 Mbps = 2^10 Kibit/s = 2^20 bit/s**）。

## 环境要求

- **工具链**：支持 C++17 的编译器（如 GCC、Clang、MSVC）。
- **指令集**：实现依赖 **AVX2**（及与之配套的 SSE）。若使用 GCC/Clang，请开启 `-mavx2`，或使用 `-march=native` 在本机启用可用扩展。

## 构建与运行

在仓库根目录执行（示例使用 g++）：

**正确性测试**

```shell
g++ -std=c++17 -O3 -mavx2 -o ublock_test.exe src/test.cpp src/ublock_gong25.cpp
./ublock_test.exe
```

运行成功则打印：`All uBlock (gong25) tests passed.`

**速度测试**

```shell
g++ -std=c++17 -O3 -mavx2 -o speed_test.exe src/speed.cpp src/ublock_gong25.cpp
./speed_test.exe
```

将依次输出三种参数集下 **加密**（密钥扩展 + 加密）与 **解密**（密钥扩展 + 解密）的吞吐量（Mbps）。
