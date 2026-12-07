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
    add_files("src/*.c")
    
