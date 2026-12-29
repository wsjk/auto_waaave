# Teach Mesa's no-op vc4 driver the calls it lacks, and print shader sizes.
import glob
f=glob.glob('/mesa/src/**/vc4_noop.c',recursive=True)[0]; s=open(f).read()
s=s.replace('static ioctl_fn_t driver_ioctls[] = {','''static int
shader_bo(int fd, unsigned long request, void *arg)
{
        struct drm_vc4_create_shader_bo *c = arg;
        struct drm_vc4_create_bo b = { .size = c->size };
        int r = vc4_ioctl_create_bo(fd, DRM_IOCTL_VC4_CREATE_BO, &b);
        c->handle = b.handle;
        return r;
}
static ioctl_fn_t driver_ioctls[] = {
        [DRM_VC4_CREATE_SHADER_BO] = shader_bo,
        [DRM_VC4_SUBMIT_CL] = vc4_ioctl_noop,
        [DRM_VC4_WAIT_SEQNO] = vc4_ioctl_noop,
        [DRM_VC4_WAIT_BO] = vc4_ioctl_noop,
        [DRM_VC4_SET_TILING] = vc4_ioctl_noop,
        [DRM_VC4_GEM_MADVISE] = vc4_ioctl_noop,''')
open(f,'w').write(s)
f='/mesa/src/gallium/drivers/vc4/vc4_qpu_emit.c'; s=open(f).read()
s=s.replace('''        if (VC4_DBG(SHADERDB)) {
''','''        if (VC4_DBG(SHADERDB)) {
                fprintf(stderr, "SDB prog %d %s inst %d threads %d cycles %d\\n", c->program_id, qir_get_stage_name(c->stage), c->qpu_inst_count, 1 + c->fs_threaded, cycles);
''',1)
open(f,'w').write(s)
