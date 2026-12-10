# Polecenia CubeMX2 (cube mx / cube cube-agentic-ai-mx2-skill) wykonane przez agenta,
# wyciag z logu przebiegu, w kolejnosci. Sciezki zamienione na wzgledne (. = folder projektu).
# To zapis tego, co zrobil agent, a nie skrypt do bezmyslnego uruchomienia.

cube cube-agentic-ai-mx2-skill --check-pins -p "./NUCLEO-C562RE.ioc2" --pins PA2,PA3,PC13,PA5 ; cube --with 1.2.0 mx parts --help

cube --with 1.2.0 mx parts get-mounted-parts -p "./NUCLEO-C562RE.ioc2" > "$TEMP/mx_parts.json" 2>&1; cat "$TEMP/mx_parts.json" | head -c 6000

cube --with 1.2.0 mx pinout pin -p "./NUCLEO-C562RE.ioc2" --pin PA5 --short ; cube --with 1.2.0 mx pinout pin -p "./NUCLEO-C562RE.ioc2" --pin PC13 --short

I="./NUCLEO-C562RE.ioc2" && cube --with 1.2.0 mx peripherals list -p "$I" --enabled > "$TEMP/mx_en.json" 2>&1; cat "$TEMP/mx_en.json" | head -50

I="./NUCLEO-C562RE.ioc2" && cube --with 1.2.0 mx peripherals enable -p "$I" --peripheral USART2 --mode Async && cube --with 1.2.0 mx pinout assign-signal -p "$I" --pin PA5 --signal GPIO && cube --with 1.2.0 mx pinout assign-signal -p "$I" --pin PC13 --signal GPIO && cube --with 1.2.0 mx project save -p "$I" && ( cube cube-agentic-ai-mx2-skill --check-pins -p "$I" --pins PA2,PA3,PA5,PC13; cube cube-agentic-ai-mx2-skill --check-gpio-mode-path -p "$I" --pin PA5; cube cube-agentic-ai-mx2-skill --check-gpio-mode-path -p "$I" --pin PC13 )

I="./NUCLEO-C562RE.ioc2" && cube cube-agentic-ai-mx2-skill --list-parameters -p "$I" -r USART2 --match '^(basic/(baud_rate|parity|word_length|stop_bit|direction|hw_flow_ctl)|system/gpio/.*)$'; cube cube-agentic-ai-mx2-skill --list-parameters -p "$I" -r default_gpio_group_id --match '^pins/(PA5|PC13)/(basic/(mode|pull)|label_name)$'

I="./NUCLEO-C562RE.ioc2" && cube --with 1.2.0 mx sw-config set-multiple-parameters -p "$I" -r USART2 --parameters '[{"path":"basic/baud_rate","value":"115200"},{"path":"basic/word_length","value":"8"},{"path":"basic/parity","value":"NONE"},{"path":"basic/stop_bit","value":"1"},{"path":"basic/direction","value":"TX"}]' && cube --with 1.2.0 mx sw-config set-multiple-parameters -p "$I" -r default_gpio_group_id --parameters '[{"path":"pins/PA5/basic/mode","value":"OUTPUT"},{"path":"pins/PA5/label_name","value":"[\"LD2\"]"},{"path":"pins/PC13/basic/mode","value":"INPUT"},{"path":"pins/PC13/basic/pull","value":"NO"},{"path":"pins/PC13/label_name","value":"[\"USER_BUTTON\"]"}]' && cube --with 1.2.0 mx project save -p "$I" && cube --with 1.2.0 mx sw-config set-parameter-value -p "$I" -r default_gpio_group_id --parameter-path "pins/PC13 (USER_BUTTON)/basic/enable_exti" -v true

I="./NUCLEO-C562RE.ioc2" && cube cube-agentic-ai-mx2-skill --list-parameters -p "$I" -r default_gpio_group_id --match '^pins/(PA5|PC13)[^/]*/(basic/.*|label_name)$'

I="./NUCLEO-C562RE.ioc2" && cube --with 1.2.0 mx sw-config set-parameter-value -p "$I" -r default_gpio_group_id --parameter-path "pins/PC13/basic/enable_exti" -v true && cube --with 1.2.0 mx project save -p "$I" && cube cube-agentic-ai-mx2-skill --list-parameters -p "$I" -r default_gpio_group_id --match '^pins/PC13/basic/exti_config.*$'

I="./NUCLEO-C562RE.ioc2" && cube --with 1.2.0 mx sw-config set-multiple-parameters -p "$I" -r default_gpio_group_id --parameters '[{"path":"pins/PC13/basic/exti_config@/Exti line/basic/mode","value":"INTERRUPT"},{"path":"pins/PC13/basic/exti_config@/Exti line/basic/trigger_detection","value":"RISING"},{"path":"pins/PC13/basic/exti_config@/Exti line/basic/interruption/enable_interruption","value":"true"},{"path":"pins/PC13/basic/exti_config@/Exti line/basic/interruption/irq_handler_generation","value":"true"},{"path":"pins/PC13/basic/exti_config@/Exti line/basic/interruption/nvic@/EXTI13/priority","value":"5"}]' && cube --with 1.2.0 mx project save -p "$I" && ( cube cube-agentic-ai-mx2-skill --check-pins -p "$I"; cube cube-agentic-ai-mx2-skill --check-generate -p "$I" )

I="./NUCLEO-C562RE.ioc2" && cube --with 1.2.0 mx ide-project generate -p "$I" --format CMake --destination "." --force --diff overwrite_with_backup --source include-packs-from-local --build-target ".debug_GCC+NUCLEO-C562RE" && cube --with 1.2.0 mx project save -p "$I"
