option("ARM_CORTEX_M")
    set_default(false)
    set_showmenu(true)
    add_defines("ENABLE_ARM_CORTEX_M")
    after_check(function (option)
        if has_config("ARM_CORTEX_R") or has_config("ARM_CORTEX_A") or has_config("RISCV") then
            option:enable(false)
        end
    end)
option("ARM_CORTEX_R")
    set_default(false)
    set_showmenu(true)
    add_defines("ENABLE_ARM_CORTEX_R")
    after_check(function (option)
        if has_config("ARM_CORTEX_M") or has_config("ARM_CORTEX_A") or has_config("RISCV") then
            option:enable(false)
        end
    end)

option("ARM_CORTEX_A")
    set_default(false)
    set_showmenu(true)
    add_defines("ENABLE_ARM_CORTEX_A")
    after_check(function (option)
        if has_config("ARM_CORTEX_M") or has_config("ARM_CORTEX_R") or has_config("RISCV") then
            option:enable(false)
        end
    end)

option("RISCV")
    set_default(false)
    set_showmenu(true)
    add_defines("ENABLE_RISCV")
    after_check(function (option)
        if has_config("ARM_CORTEX_M") or has_config("ARM_CORTEX_R") or has_config("ARM_CORTEX_A") then
            option:enable(false)
        end
    end)
    

target("wcc_helios")
    set_kind("binary")
    set_languages("c++17")
    local arm_sdk = os.getenv("ARM_GCC_SDK")
    local gxx = "arm-none-eabi-g++"
    if arm_sdk then
        gxx = arm_sdk .. "\\bin\\arm-none-eabi-g++"
    end
    set_toolset("cxx", gxx)
    set_toolset("ld", gxx)
    set_toolset("sh", gxx)

    add_includedirs(".")
    add_headerfiles("Kernel/*.hpp", "ResourceTools/*.hpp")

    add_files("src/*.cpp", "src/*.c")

    if has_config("ARM_CORTEX_M") then
        -- Cortex-M7：FPU 配置依具体芯片而定，可按需调整
        add_cxflags("-mcpu=cortex-m7", "-mthumb", "-mfpu=fpv5-d16")
        add_cxflags("-mfloat-abi=hard", {force = true})
    end

