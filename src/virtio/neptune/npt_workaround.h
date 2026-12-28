/*
 * Copyright 2026 Turing Software LLC
 * SPDX-License-Identifier: MIT
 *
 * Guest-side access to the host backend's workaround flags. The host reports
 * the NPT_WA_* bits for the loaded backend once at ring create; the guest reads
 * them from the primary ring blob and gates the corresponding host-backend-
 * specific shader/cap patches on them.
 */
#ifndef NPT_WORKAROUND_H
#define NPT_WORKAROUND_H

#include <stdint.h>

/* The workaround bits (NPT_WA_*) are the protocol's, defined for both ends in
 * neptune-protocol/npt_protocol_transport.h.  The ones Triton tests are
 * repeated here, word for word: this header deliberately includes nothing but
 * <stdint.h>, because the Triton translation units include the real Windows
 * DXGI/D3D11 headers, and pulling in the neptune protocol here would redefine
 * DXGI_FORMAT et al.  npt_device.c includes both, so the compiler compares
 * them. */
#define NPT_WA_WIDEN_SCALAR_VS_INPUT_MASK        (1u << 0)
#define NPT_WA_TYPE_VS_INPUT_FROM_VERTEX_FORMAT  (1u << 1)
#define NPT_WA_LINEARIZE_NOPERSPECTIVE_PS_INPUT  (1u << 2)

/* Fixed byte offset within every ring blob's header (head@0, tail@64,
 * status@128, buffer@192) at which the host writes the workaround-flags word.
 * Lands in the free 132..192 gap, 4-aligned and disjoint from the other
 * host-owned words. */
#define NPT_RING_WORKAROUND_OFFSET 160u

/* The host workaround flags (NPT_WA_* bits, without NPT_WA_FLAGS_PRESENT) that
 * the host reported for this device's backend. Read once from the primary ring
 * blob and cached; returns 0 before the host has written the word or when no
 * device exists. Safe to call from any Triton shader/query path. */
uint32_t npt_host_workaround_flags(void);

#endif /* NPT_WORKAROUND_H */
