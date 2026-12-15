/*
 * r8q: pasted into xnuloader/loader.c next to platform_redwood and added to platforms[].
 * Every value is explained in docs/PORTING.md ("The loader").
 */
static const struct platform platform_r8q = {
	/* Galaxy S20 FE 5G (SM-G781B, SM8250 "kona"): the y2q's twin as far as these drivers go (the same GIC,
	 * peripheral window, core layout and cont_splash_region; checked against Mu-Silicium's r8q.dtb, board-id 06).
	 * The framebuffer base does NOT tell it apart from the y2q/z3q: build the loader with LOADER_TARGET=r8q
	 * (common/build.sh does that from UEFI_TARGET). */
	.name = "r8q", .io_base = 0x00400000, .io_size = 0x3FC00000,
	.gic_dist = 0x17A00000, .gic_redist = 0x17A60000, .uart = 0, .log_other_cpu = 1,
	.cores = 8, .core_shift = 8,                     /* cpu@0-700: MPIDR's second affinity field */
	.small_cores = 0x0f,             /* cpu@0-300 capacity 0x1c0 (A55), cpu@400-600 0x3ff, cpu@700 0x400 */
	.fb_base = 0x9C000000,           /* cont_splash_region@9c000000, 0x2300000 -- same as y2q/z3q */
	/* the port's own "darwin" partition on this phone's UFS: 0 (none) until it is carved off userdata
	 * (tools/userdata-carve.py) and the loader and kernel know its LBA */
	.darwin_first = 0, .darwin_last = 0,
};