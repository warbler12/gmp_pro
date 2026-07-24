# 2026-07-24 FSBB SIL 工作记录

## 协作规则

- 任何代码、工程、模型、配置、README 修改前，必须先得到用户明确允许。
- README 每次整理只保留当天内容；非当天记录应删除，不在 README 中继续累计。
- README 记录结论、依据、命令和验证结果；不记录逐字内部推理。
- 当前阶段不修改 `src/user_main.c`。

## 当前任务

保持 `BUILD_LEVEL == 1`，只做开环链路验证：

- ADC raw -> PU 的转换是否正确。
- `v_req / v_in` 是否符合预期。
- Buck / Boost compare 输出是否符合 FSBB 调制公式。
- Simulink 中 compare -> 开关占空比的映射、极性、死区是否正确。

当前已按授权将 Windows SIL 调回开环：

- `project/simulate/xplt/ctrl_settings.h`
  - `BUILD_LEVEL` = 1
  - 基值和关键额定值按 `/F280039_Iris_node` 对齐

## 当前进度

已完成：

- Windows SIL / Simulink 侧按 `/F280039_Iris_node` 定基值：`CTRL_VOLTAGE_BASE = 34 V`，`CTRL_CURRENT_BASE = 14.14 A`。
- 仅修改 simulate 侧输出工作范围：输入保持 `24 V`，输出范围为 `6 V` 到 `100 V`。
- `BUILD_LEVEL == 1` 开环参考已改为阶跃，不再经过 `ramp_v` 斜坡。
- `pwm_cmp[0]`、`pwm_cmp[1]` 分别确认为 Buck / Boost compare。
- Simulink PWM 逻辑已确认：当前 compare 逻辑为等效 up-down / center-aligned PWM，`PWM OUTPUT` 为约 `C / CMP_MAX` 占空比，`PWM OUTPUT N` 为互补带死区通道。
- 已补充 `d_boost = duty_min = 0.05` 的 bootstrap 刷新含义。
- 当前输入和输出电压稳态值已满足验证要求。
- Windows SIL 工程最近一次构建结果：成功，`11` 个既有警告，`0` 个错误。

未完成 / 当前问题：

- 参考电压阶跃时，输出电压和电感电流振荡仍明显。
- 在“开环 + 阶跃 + 不加斜率限制”的约束下，控制器没有主动阻尼能力；后续只能通过功率级阻尼、负载、初始条件、占空比组合对比，或进入闭环来继续处理。
- `project/f280039c_Iris_node` 先不随 simulate 侧输出范围修改。

## 已知仿真现象

用户观测：

- `I_L` 超调明显，最大约 `+/-0.37 p.u.`，稳定后约 `0.01 p.u.`。
- `I_load` 为 `1e-3` 数量级。
- 旧 SIL 基值下曾观测 `v_in` 约 `0.2 p.u.`、`v_out` 约 `0.154 p.u.`。
- 改按 `/F280039_Iris_node` 基值后，用户观测稳态 `v_out` 约 `0.096 p.u.`，电流仍为 `1e-3` 数量级。
- 实际负载 `Rload = 180 ohm`。

按 `/F280039_Iris_node` 基值：

- `CTRL_VOLTAGE_BASE = 34 V`，所以 `Vin = 24 V` 对应约 `0.7059 p.u.`。
- `FSBB_OUTPUT_VOLTAGE = 12 V`，对应 `v_req = 12 / 34 = 0.3529 p.u.`。
- `CTRL_CURRENT_BASE = 14.14 A`。
- 若 `v_out = 0.096 p.u.`，物理电压约 `3.26 V`。
- `Rload = 180 ohm` 时，`3.26 V` 对应负载电流约 `0.018 A`，折合约 `0.0013 p.u.`，与当前 `I_load` 的 `1e-3` 数量级一致。
- 若达到 `12 V`，负载电流约 `0.0667 A`，折合约 `0.0047 p.u.`。

## 开环理论映射

当前开环路径在 `BUILD_LEVEL == 1` 下使用：

```c
dcdc_core.v_target = g_v_out_ref_user;
v_req = dcdc_core.v_target;
v_req = ctl_sat(v_req, dcdc_core.out_max, dcdc_core.out_min);
ctl_step_fsbb_modulator(&fsbb_mod, v_req, adc_v_in.control_port.value);
```

当前已按授权改为阶跃参考；稳态目标为：

- `v_req = 12 / 34 = 0.3529 p.u.`
- `v_in = 24 / 34 = 0.7059 p.u.`
- `M = v_req / v_in = 0.5`

FSBB 调制器参数：

- `duty_min = 0.05`
- `duty_max = 0.95`
- `m_low = 0.90`
- `m_high = 1.10`
- `CTRL_PWM_CMP_MAX = 2999`

稳态 `M = 0.5 <= m_low`，应进入纯 Buck 区：

- `d_boost = duty_min = 0.05`
- `d_buck = M * (1 - d_boost) = 0.5 * 0.95 = 0.475`
- 预期 Buck compare 约 `0.475 * 2999 = 1425`
- 预期 Boost compare 约 `0.05 * 2999 = 150`

这里的“纯 Buck 区”表示主功率调节由 Buck 桥臂完成，不表示 Boost 桥臂一定完全静止。代码保留 `d_boost = duty_min = 0.05` 的原因是 bootstrap 刷新：

- 常见半桥高边驱动使用 bootstrap 电容给高边驱动供电。
- bootstrap 电容通常需要在低边导通、开关节点被拉低时重新充电。
- 如果某个桥臂长期保持固定状态，bootstrap 电容可能无法刷新，高边驱动电压会下降。
- 因此在纯 Buck 区仍给 Boost 桥臂一个最小开关占空比，用于刷新驱动电源，而不是让 Boost 桥臂承担主要调压。
- 如果 Simulink 模型使用理想门极驱动、没有 bootstrap 供电影响，可以对比测试 `d_boost = 0`、`d_buck = M`；但真机映射仍需按驱动器供电约束处理。

如果 `Vin = 24 V`、`Vref = 12 V` 时控制器稳态输出接近上述 compare，但 Simulink 输出电压明显偏离 `12 V`，则优先检查 Simulink 侧 ADC 标幺基值、compare 到门极占空比的极性、归一化、死区或开关映射是否与 `/F280039_Iris_node` 一致。

## 初步原因判断

当前现象更像开环功率级/模型映射问题，不应先按闭环 PI 参数问题处理。

重点原因候选：

- `Rload = 180 ohm` 属轻载，输出电容和电感储能在启动阶段容易造成电压、电感电流振荡。
- FSBB 调制器为保证 bootstrap，Boost 桥臂最小占空比固定为 `0.05`，轻载时可能影响实际输出增益。
- Simulink 模型的 PWM compare 解释可能与控制器约定不一致，例如中心对齐计数、比较方向、负逻辑、互补驱动或死区注入。
- 开环参考阶跃会激发轻载 LC 振荡；`L = 1.5 mH`、`Cout = 440 uF` 时 LC 谐振频率约 `196 Hz`，建议用快斜坡或 compare slew limit 做启动。

## 需要用户补充的电路参数

为了完成开环映射验证，请优先提供：

- Simulink 中 Buck / Boost 两路 `pwm_cmp` 到四个 MOSFET gate 的映射表。
- PWM 计数方式：up-count 还是 up-down count；compare 满足什么条件时 gate 为高。
- 是否存在负逻辑、互补输出、死区模块；死区时间是多少。
- 四个开关的初始状态和禁用状态。
- `L`、电感 DCR / ESR。
- `Cout`、`Cout ESR`，以及输出电容初始电压。
- `Cin`、输入源内阻或输入滤波参数。
- MOSFET / diode 模型：导通电阻、体二极管压降、是否理想开关。
- ADC 生成公式：Vin、Vout、IL、Iload 从物理量到 `adc_result[]` 的增益、偏置、量化位数。
- 控制器采样周期、Simulink power stage 步长、PWM 载波周期是否一致。

## 当前验证步骤

1. 运行 `BUILD_LEVEL 1`。
2. 记录 `monitor[0]` Vin、`monitor[1]` Vout、`monitor[2]` IL、`monitor[3]` Iload。
3. 同时记录 `pwm_cmp[0]`、`pwm_cmp[1]`。
4. 在稳态 `Vin ~= 0.7059 p.u.`、`v_req ~= 0.3529 p.u.` 时，检查 compare 是否接近 Buck `1425`、Boost `150`。
5. 在 Simulink 内检查这两个 compare 实际生成的 Buck / Boost gate 占空比是否分别约为 `0.475` 和 `0.05`。

## 今日验证结果

静态确认：

- `adc_result[0]` -> `adc_v_in`
- `adc_result[1]` -> `adc_v_out`
- `adc_result[2]` -> `adc_i_L`
- `adc_result[3]` -> `adc_i_load`
- `pwm_cmp[0]` -> Buck compare
- `pwm_cmp[1]` -> Boost compare
- `/F280039_Iris_node` 基值：`CTRL_VOLTAGE_BASE = 34 V`，`CTRL_CURRENT_BASE = 14.14 A`
- `/F280039_Iris_node` 功率级参数：`FSBB_CIN = 440 uF`，`FSBB_COUT = 440 uF`，`FSBB_L = 1.5 mH`
- `/F280039_Iris_node` PWM 参数：`CTRL_PWM_CMP_MAX = 2999`，`CTRL_PWM_DEADBAND_CMP = 50`
- 已将 `project/simulate/xplt/ctrl_settings.h` 同步到上述基值、PWM 参数和输入额定值。
- 当前只改 simulate 侧：`FSBB_INPUT_VOLTAGE = 24 V`，输出范围保持 `FSBB_OUTPUT_VOLTAGE_MIN = 6 V`、`FSBB_OUTPUT_VOLTAGE_MAX = 100 V`。

Build 命令：

```powershell
$oldPath = [Environment]::GetEnvironmentVariable('Path', 'Process')
[Environment]::SetEnvironmentVariable('PATH', $null, 'Process')
[Environment]::SetEnvironmentVariable('Path', $oldPath, 'Process')
& 'C:\Program Files\Microsoft Visual Studio\2022\Professional\MSBuild\Current\Bin\amd64\MSBuild.exe' 'project\simulate\GMP_FSBB_simulink.sln' /p:Configuration=Debug /p:Platform=x64 /m:1 /p:BuildInParallel=false /p:UseMultiToolTask=false
```

Build 结果：

```text
已成功生成。
11 个警告
0 个错误
```

警告仍为既有类型：`gmp_mem_presp.c` 指针/`uint32_t` 转换、`ctl_mc_mtr_protection.c` 类型截断、`xplt.peripheral.cpp` double 到 `parameter_gt` 截断。
