# 项目约定

本项目为 STM32 工程。在本仓库中工作时，必须遵守以下规则。

## CMake 配置

- **只允许修改根路径下的 `CMakeLists.txt`。**
- 不要修改子目录中的 CMake 配置文件（例如 `cmake/` 目录下的文件、由 CubeMX 生成的 CMake 片段等）。
- 如需调整构建配置，一律在根目录的 `CMakeLists.txt` 中完成。

## 代码编写位置

- 在 `main.c` 等由 STM32CubeMX 生成的文件中编写代码时，**必须把代码写在 `USER CODE` 注释对之间**，例如：

  ```c
  /* USER CODE BEGIN 2 */
  // 在这里编写你的代码
  /* USER CODE END 2 */
  ```

- 不要在 `USER CODE BEGIN` / `USER CODE END` 注释对之外添加代码，否则重新运行 CubeMX 生成代码时会被覆盖丢失。
- 保持注释对本身不变，只在其内部增删内容。

## 输出语言

- **必须使用中文输出。** 所有回复、说明、总结等面向用户的内容都要用中文表达。
