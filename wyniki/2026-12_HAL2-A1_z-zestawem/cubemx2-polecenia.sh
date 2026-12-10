# Polecenia CubeMX2 (cube mx / cube cube-agentic-ai-mx2-skill) wykonane przez agenta,
# wyciag z logu przebiegu, w kolejnosci. Sciezki zamienione na wzgledne (. = folder projektu).
# To zapis tego, co zrobil agent, a nie skrypt do bezmyslnego uruchomienia.

grep -qE "^isReadOnlyIoc2 = true" "./NUCLEO-C562RE.ioc2"; echo "readonly_exit=$?"; cube cube-agentic-ai-mx2-skill --check-pins -p "./NUCLEO-C562RE.ioc2" --pins PC13,PA5,PA2,PA3

cube --with 1.2.0 mx peripherals list -p "./NUCLEO-C562RE.ioc2" --enabled; cube --with 1.2.0 mx parts get-mounted-parts --help

cube --with 1.2.0 mx parts get-mounted-parts -p "./NUCLEO-C562RE.ioc2"

P="./NUCLEO-C562RE.ioc2"; cube --with 1.2.0 mx pinout assign-signal -p "$P" --pin PA5 --signal GPIO && cube --with 1.2.0 mx pinout assign-signal -p "$P" --pin PC13 --signal GPIO && cube --with 1.2.0 mx peripherals enable -p "$P" --peripheral USART2 --mode Async && cube --with 1.2.0 mx sw-config set-parameter-value -p "$P" -r USART2 --parameter-path "basic/baud_rate" -v 115200 && cube --with 1.2.0 mx project save -p "$P" && ( cube cube-agentic-ai-mx2-skill --check-pins -p "$P"; cube cube-agentic-ai-mx2-skill --check-gpio-mode-path -p "$P" --pin PA5; cube cube-agentic-ai-mx2-skill --check-gpio-mode-path -p "$P" --pin PC13 )

P="./NUCLEO-C562RE.ioc2"; cube cube-agentic-ai-mx2-skill --list-parameters -p "$P" -r default_gpio_group_id --match '^pins/(PA5|PC13)/'

P="./NUCLEO-C562RE.ioc2"; R=default_gpio_group_id; cube --with 1.2.0 mx sw-config set-parameter-value -p "$P" -r $R --parameter-path "pins/PA5/basic/mode" -v OUTPUT && cube --with 1.2.0 mx sw-config set-parameter-value -p "$P" -r $R --parameter-path "pins/PA5/label_name" -v '["LD2"]' && cube --with 1.2.0 mx sw-config set-parameter-value -p "$P" -r $R --parameter-path "pins/PC13/basic/mode" -v INPUT && cube --with 1.2.0 mx sw-config set-parameter-value -p "$P" -r $R --parameter-path "pins/PC13/label_name" -v '["B1"]' && cube --with 1.2.0 mx project save -p "$P" && cube --with 1.2.0 mx sw-config set-parameter-value -p "$P" -r $R --parameter-path "pins/PC13/basic/enable_exti" -v true && cube --with 1.2.0 mx project save -p "$P" && cube cube-agentic-ai-mx2-skill --list-parameters -p "$P" -r $R --match '^pins/(PA5 \(LD2\)|PC13 \(B1\)|PA5|PC13)/'

P="./NUCLEO-C562RE.ioc2"; R=default_gpio_group_id; cube --with 1.2.0 mx sw-config set-parameter-value -p "$P" -r $R --parameter-path "pins/PC13/basic/exti_config@/Exti line/basic/mode" -v INTERRUPT && cube --with 1.2.0 mx sw-config set-parameter-value -p "$P" -r $R --parameter-path "pins/PC13/basic/exti_config@/Exti line/basic/trigger_detection" -v RISING && cube --with 1.2.0 mx sw-config set-parameter-value -p "$P" -r $R --parameter-path "pins/PC13/basic/exti_config@/Exti line/basic/interruption/nvic@/EXTI13/priority" -v 5 && cube --with 1.2.0 mx project save -p "$P" && ( cube cube-agentic-ai-mx2-skill --check-pins -p "$P" --pins PA5,PC13,PA2,PA3; cube cube-agentic-ai-mx2-skill --check-generate -p "$P" )

P="./NUCLEO-C562RE.ioc2"; cube --with 1.2.0 mx ide-project generate -p "$P" --format CMake --destination "." --force --diff overwrite_with_backup --source include-packs-from-local --build-target ".debug_GCC+NUCLEO-C562RE" && cube --with 1.2.0 mx project save -p "$P"
