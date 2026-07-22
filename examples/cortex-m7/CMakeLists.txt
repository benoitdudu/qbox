

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
else()
    # -----------------------------------------------------------
    # Part of the qbox build.
    # Produces the hello-qbox-vp-cortex-m7 binary
    # -----------------------------------------------------------

    # --- VP binary -------------------------------------------
    add_executable(hello-qbox-vp-cortex-m7
        ${CMAKE_CURRENT_SOURCE_DIR}/main.cc
    )

    if(APPLE)
        target_link_options(hello-qbox-vp-cortex-m7 PRIVATE
            "LINKER:-dead_strip_dylibs")
    else()
        target_link_options(hello-qbox-vp-cortex-m7 PRIVATE
            "LINKER:-as-needed")
    endif()

    target_link_libraries(hello-qbox-vp-cortex-m7 PRIVATE
        ${TARGET_LIBS}
    )

    set_target_properties(hello-qbox-vp-cortex-m7 PROPERTIES
        INSTALL_RPATH
        "$ORIGIN/../../../lib;$ORIGIN/../../../lib/libqemu"
    )

    # Firmware (cross-compilation)
    set(HELLO_ELF
        ${CMAKE_CURRENT_SOURCE_DIR}/build/hello)

    add_custom_command(
        OUTPUT
            ${HELLO_ELF}_fake_to_allow_rebuild
            ${HELLO_ELF}
        COMMAND ${CMAKE_COMMAND} -B ${CMAKE_CURRENT_SOURCE_DIR}/build/ -S ${CMAKE_CURRENT_SOURCE_DIR}/embedded_code
        COMMAND ${CMAKE_COMMAND} --build ${CMAKE_CURRENT_SOURCE_DIR}/build/
        COMMENT "Cross-compiling hello for arm-none-eabi"
    )

    add_custom_target(hello-qbox-firmware-cm7 ALL
        DEPENDS ${HELLO_ELF}
    )
endif()
