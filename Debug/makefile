################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include Drivers/STM32F4xx_HAL_Driver/Src/subdir.mk
-include Core/Startup/subdir.mk
-include Core/Src/subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := Fast_Fourier_Transform_CMSIS_DSP_Lib
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
EXECUTABLES += \
Fast_Fourier_Transform_CMSIS_DSP_Lib.elf \

MAP_FILES += \
Fast_Fourier_Transform_CMSIS_DSP_Lib.map \

SIZE_OUTPUT += \
default.size.stdout \

OBJDUMP_LIST += \
Fast_Fourier_Transform_CMSIS_DSP_Lib.list \


# All Target
all: main-build

# Main-build Target
main-build: Fast_Fourier_Transform_CMSIS_DSP_Lib.elf secondary-outputs

# Tool invocations
Fast_Fourier_Transform_CMSIS_DSP_Lib.elf Fast_Fourier_Transform_CMSIS_DSP_Lib.map: $(OBJS) $(USER_OBJS) C:\Users\iremm\Desktop\Kodlar\ 2\Fast_Fourier_Transform_CMSIS_DSP_Lib\STM32F407VGTX_FLASH.ld makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-gcc -o "Fast_Fourier_Transform_CMSIS_DSP_Lib.elf" @"objects.list" $(USER_OBJS) $(LIBS) -mcpu=cortex-m4 -T"C:\Users\iremm\Desktop\Kodlar 2\Fast_Fourier_Transform_CMSIS_DSP_Lib\STM32F407VGTX_FLASH.ld" --specs=nosys.specs -Wl,-Map="Fast_Fourier_Transform_CMSIS_DSP_Lib.map" -Wl,--gc-sections -static -L../Drivers/CMSIS/Lib/GCC --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -Wl,--start-group -lc -lm -Wl,--end-group
	@echo 'Finished building target: $@'
	@echo ' '

default.size.stdout: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-size  $(EXECUTABLES)
	@echo 'Finished building: $@'
	@echo ' '

Fast_Fourier_Transform_CMSIS_DSP_Lib.list: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objdump -h -S $(EXECUTABLES) > "Fast_Fourier_Transform_CMSIS_DSP_Lib.list"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) Fast_Fourier_Transform_CMSIS_DSP_Lib.elf Fast_Fourier_Transform_CMSIS_DSP_Lib.list Fast_Fourier_Transform_CMSIS_DSP_Lib.map default.size.stdout
	-@echo ' '

secondary-outputs: $(SIZE_OUTPUT) $(OBJDUMP_LIST)

fail-specified-linker-script-missing:
	@echo 'Error: Cannot find the specified linker script. Check the linker settings in the build configuration.'
	@exit 2

warn-no-linker-script-specified:
	@echo 'Warning: No linker script specified. Check the linker settings in the build configuration.'

.PHONY: all clean dependents main-build fail-specified-linker-script-missing warn-no-linker-script-specified

-include ../makefile.targets
