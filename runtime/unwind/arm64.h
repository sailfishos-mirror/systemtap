/* -*- linux-c -*-
 *
 * ARM dwarf unwinder header file
 * Copyright (C) 2011 Red Hat, Inc.
 *
 * This file is part of systemtap, and is free software.  You can
 * redistribute it and/or modify it under the terms of the GNU General
 * Public License (GPL); either version 2, or (at your option) any
 * later version.
 */
#ifndef _STP_ARM64_UNWIND_H
#define _STP_ARM64_UNWIND_H

#include <linux/sched.h>
#include <asm/ptrace.h>

#define _stp_get_unaligned(ptr) (*(ptr))

#define UNW_PC(frame)        (frame)->regs.pc
#define UNW_SP(frame)        (frame)->regs.sp

#define STACK_LIMIT(ptr)     (((ptr) - 1) & ~(THREAD_SIZE - 1))

#define UNW_REGISTER_INFO \
	PTREGS_INFO(regs[0]), \
	PTREGS_INFO(regs[1]), \
	PTREGS_INFO(regs[2]), \
	PTREGS_INFO(regs[3]), \
	PTREGS_INFO(regs[4]), \
	PTREGS_INFO(regs[5]), \
	PTREGS_INFO(regs[6]), \
	PTREGS_INFO(regs[7]), \
	PTREGS_INFO(regs[8]), \
	PTREGS_INFO(regs[9]), \
	PTREGS_INFO(regs[10]), \
	PTREGS_INFO(regs[11]), \
	PTREGS_INFO(regs[12]), \
	PTREGS_INFO(regs[13]), \
	PTREGS_INFO(regs[14]), \
	PTREGS_INFO(regs[15]), \
	PTREGS_INFO(regs[16]), \
	PTREGS_INFO(regs[17]), \
	PTREGS_INFO(regs[18]), \
	PTREGS_INFO(regs[19]), \
	PTREGS_INFO(regs[20]), \
	PTREGS_INFO(regs[21]), \
	PTREGS_INFO(regs[22]), \
	PTREGS_INFO(regs[23]), \
	PTREGS_INFO(regs[24]), \
	PTREGS_INFO(regs[25]), \
	PTREGS_INFO(regs[26]), \
	PTREGS_INFO(regs[27]), \
	PTREGS_INFO(regs[28]), \
	PTREGS_INFO(regs[29]), \
	PTREGS_INFO(regs[30]), \
	PTREGS_INFO(sp), \
	PTREGS_INFO(pc) \

#define DWARF_REG_MAP(r) \
        ((r >= 0 && r <= 31) ? r /* regs[0-30] + sp */	\
         : 9999)

#define UNW_PC_IDX 32
#define UNW_SP_IDX 31

/* Use default rules. The stack pointer should be set from the CFA.
   And the instruction pointer should be set from the return address
   column (which normally is the link register (regs[30]). */

static inline void arch_unw_init_frame_info(struct unwind_frame_info *info,
                                            /*const*/ struct pt_regs *regs,
					    int sanitize)
{
	if (&info->regs == regs) { /* happens when unwinding kernel->user */
		info->call_frame = 1;
		return;
	}

	memset(info, 0, sizeof(*info));
	info->regs = *regs;
}

#endif /* _STP_ARM64_UNWIND_H */
