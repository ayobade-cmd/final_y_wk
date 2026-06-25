################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
%.o: ../%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: Arm Compiler'
	"C:/ti/ccs/ccs1250/ccs/tools/compiler/ti-cgt-armllvm_3.2.0.LTS/bin/tiarmclang.exe" -c -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -Og -I"C:/ti/ccs/ccs1250/ccs/tools/compiler/ti-cgt-armllvm_3.2.0.LTS/include" -I"C:/ti/mspm0_sdk_2_08_00_04/source/ti/driverlib" -I"C:/ti/mspm0_sdk_2_08_00_04/source/third_party/CMSIS/Core/Include" -I"C:/ti/mspm0_sdk_2_08_00_04/source" -I"C:/Users/Administrator/M0_workspace/system_to_be_deployed" -I"C:/ti/ccs/ccs1250/ccs/tools/compiler/ti-cgt-armllvm_3.2.0.LTS/include" -D__MSPM0G3507__ -g -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)" -I"C:/Users/Administrator/M0_workspace/system_to_be_deployed/Debug/syscfg"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

build-572682479: ../new_prototype.syscfg
	@echo 'Building file: "$<"'
	@echo 'Invoking: SysConfig'
	"C:/ti/sysconfig_1.25.0/sysconfig_cli.bat" -s "C:/tiM0/mspm0_sdk_2_06_00_05/.metadata/product.json" --script "C:/Users/Administrator/M0_workspace/system_to_be_deployed/new_prototype.syscfg" -o "syscfg" --compiler ticlang
	@echo 'Finished building: "$<"'
	@echo ' '

syscfg/device_linker.cmd: build-572682479 ../new_prototype.syscfg
syscfg/device.opt: build-572682479
syscfg/device.cmd.genlibs: build-572682479
syscfg/ti_msp_dl_config.c: build-572682479
syscfg/ti_msp_dl_config.h: build-572682479
syscfg/Event.dot: build-572682479
syscfg/: build-572682479

syscfg/%.o: ./syscfg/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: Arm Compiler'
	"C:/ti/ccs/ccs1250/ccs/tools/compiler/ti-cgt-armllvm_3.2.0.LTS/bin/tiarmclang.exe" -c -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -Og -I"C:/ti/ccs/ccs1250/ccs/tools/compiler/ti-cgt-armllvm_3.2.0.LTS/include" -I"C:/ti/mspm0_sdk_2_08_00_04/source/ti/driverlib" -I"C:/ti/mspm0_sdk_2_08_00_04/source/third_party/CMSIS/Core/Include" -I"C:/ti/mspm0_sdk_2_08_00_04/source" -I"C:/Users/Administrator/M0_workspace/system_to_be_deployed" -I"C:/ti/ccs/ccs1250/ccs/tools/compiler/ti-cgt-armllvm_3.2.0.LTS/include" -D__MSPM0G3507__ -g -MMD -MP -MF"syscfg/$(basename $(<F)).d_raw" -MT"$(@)" -I"C:/Users/Administrator/M0_workspace/system_to_be_deployed/Debug/syscfg"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

startup_mspm0g350x_ticlang.o: C:/tiM0/mspm0_sdk_2_06_00_05/source/ti/devices/msp/m0p/startup_system_files/ticlang/startup_mspm0g350x_ticlang.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: Arm Compiler'
	"C:/ti/ccs/ccs1250/ccs/tools/compiler/ti-cgt-armllvm_3.2.0.LTS/bin/tiarmclang.exe" -c -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -Og -I"C:/ti/ccs/ccs1250/ccs/tools/compiler/ti-cgt-armllvm_3.2.0.LTS/include" -I"C:/ti/mspm0_sdk_2_08_00_04/source/ti/driverlib" -I"C:/ti/mspm0_sdk_2_08_00_04/source/third_party/CMSIS/Core/Include" -I"C:/ti/mspm0_sdk_2_08_00_04/source" -I"C:/Users/Administrator/M0_workspace/system_to_be_deployed" -I"C:/ti/ccs/ccs1250/ccs/tools/compiler/ti-cgt-armllvm_3.2.0.LTS/include" -D__MSPM0G3507__ -g -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)" -I"C:/Users/Administrator/M0_workspace/system_to_be_deployed/Debug/syscfg"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


