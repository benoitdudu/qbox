/*
 * This file is part of libqbox
 * Copyright (c) 2022-2023 Qualcomm Innovation Center, Inc. All Rights Reserved.
 * Author: GreenSocs 2021
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#pragma once

#include <string>

#include <tlm_utils/simple_target_socket.h>
#include <tlm_utils/simple_initiator_socket.h>
#include <libqemu-cxx/target/aarch64.h>

#include <module_factory_registery.h>

#include <armv7m-nvic.h>
#include <arm.h>

class cpu_arm_cortexM7 : public QemuCpuArm
{
private:
    tlm_utils::simple_target_socket<cpu_arm_cortexM7, DEFAULT_TLM_BUSWIDTH> tsocket{"tsocket"};
    tlm_utils::simple_initiator_socket<cpu_arm_cortexM7, DEFAULT_TLM_BUSWIDTH> isocket_to_nvic{"isocket_to_nvic"};

    void b_transport(tlm::tlm_generic_payload& trans, sc_core::sc_time& delay)
    {
        auto addr = trans.get_address();
        if (addr >= 0xe000e000 && addr < 0xe0010000) {
            trans.set_address(addr - 0xe000e000);
            isocket_to_nvic->b_transport(trans, delay);
        }
        else {
            socket->b_transport(trans, delay);
        }
    }
    unsigned int transport_dbg(tlm::tlm_generic_payload& trans)
    {
        auto addr = trans.get_address();
        if (addr >= 0xe000e000 && addr < 0xe0010000) {
            trans.set_address(addr - 0xe000e000);
            return isocket_to_nvic->transport_dbg(trans);
        }
        else {
            return socket->transport_dbg(trans);
        }
    }

public:
    tlm_utils::simple_initiator_socket<cpu_arm_cortexM7, DEFAULT_TLM_BUSWIDTH> socket{"socket"};

    cci::cci_param<bool> p_start_powered_off;
    nvic_armv7m m_nvic;
    cci::cci_param<uint64_t> p_init_nsvtor;

    cpu_arm_cortexM7(const sc_core::sc_module_name& name, sc_core::sc_object* o)
        : cpu_arm_cortexM7(name, *(dynamic_cast<QemuInstance*>(o)))
    {
    }
    cpu_arm_cortexM7(sc_core::sc_module_name name, QemuInstance& inst)
        : QemuCpuArm(name, inst, "cortex-m7-arm")
        , m_nvic("nvic", inst)
        , p_start_powered_off("start_powered_off", false,
                              "Start and reset the CPU "
                              "in powered-off state")
        , p_init_nsvtor("init_nsvtor", 0ull, "Reset vector base address")
    {
        tsocket.register_b_transport(this, &cpu_arm_cortexM7::b_transport);
        tsocket.register_transport_dbg(this, &cpu_arm_cortexM7::transport_dbg);
        QemuCpuArm::socket.bind(tsocket);
        isocket_to_nvic.bind(m_nvic.socket);
    }

    void before_end_of_elaboration() override
    {
        QemuCpuArm::before_end_of_elaboration();

        qemu::CpuArm cpu(m_dev);

        cpu.add_nvic_link();
        cpu.set_prop_bool("start-powered-off", p_start_powered_off);
        cpu.set_prop_int("init-nsvtor", p_init_nsvtor);

        /* ensure the nvic is also created */
        m_nvic.before_end_of_elaboration();

        /* setup cpu&nvic links so that we can realize both objects */
        qemu::Device nvic = m_nvic.get_qemu_dev();
        cpu.set_prop_link("nvic", nvic);
        nvic.set_prop_link("cpu", cpu);
    }
};
extern "C" void module_register();
