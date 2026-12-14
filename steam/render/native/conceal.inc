/* DVD frames only: fill undecoded macroblocks from a temporally adjacent
   reference, or extend the nearest available line of matching field parity. */
static void fill_gap(dec_state_t *d, unsigned next)
{
    if(d->i4_num_cores!=1 || !d->u2_frm_pic || d->u2_frame_width!=720 ||
       d->u2_frame_height!=480 || next>30 || d->u2_mb_y>=next || d->u2_mb_x>=45) return;
    unsigned row=d->u2_mb_y,col=0; // A corrupt variable-length code can invalidate the whole slice before the error is reported.
    pic_buf_t *ref=d->aps_ref_pics[d->e_pic_type==B_PIC ? 0:1];
    if(!ref)ref=d->aps_ref_pics[0];
    for(int c=0;c<3;c++){
        unsigned w=c?360:720,step=c?8:16;
        UWORD8 *buf=c?(c==1?d->s_cur_frm_buf.pu1_u:d->s_cur_frm_buf.pu1_v):d->s_cur_frm_buf.pu1_y;
        UWORD8 *prev=ref?(c?(c==1?ref->pu1_u:ref->pu1_v):ref->pu1_y):0;
        for(unsigned y=row*step;y<next*step;++y)
            for(unsigned x=y<(row+1)*step?col*step:0;x<w;x++)
                buf[y*w+x]=prev?prev[y*w+x]:(row?buf[(row*step-2+(y&1))*w+x]:(c?128:16));
    }
}
