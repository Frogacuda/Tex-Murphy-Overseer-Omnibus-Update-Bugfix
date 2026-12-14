/* Each DVD slice begins at a macroblock row. Decode errors can make
   the running macroblock cursor advance well beyond the real slice. */
UWORD32 slice_code=impeg2d_bit_stream_nxt(&ps_dec->s_bit_stream,32);
e_error = impeg2d_dec_slice(ps_dec);
if(ps_dec->i4_num_cores==1 && ps_dec->u2_frm_pic &&
   ps_dec->u2_frame_width==720 && ps_dec->u2_frame_height==480 &&
   slice_code>=0x101 && slice_code<=0x11e)
{
    unsigned start=slice_code-0x101;
    stream_t *bits=&ps_dec->s_bit_stream;
    if(e_error != (IMPEG2D_ERROR_CODES_T)IVD_ERROR_NONE || ps_dec->u2_mb_y!=start+1 || ps_dec->u2_mb_x!=0)
    {
        impeg2d_next_start_code(ps_dec);
        UWORD32 code=impeg2d_bit_stream_nxt(bits,32);
        unsigned next=(code>=0x101 && code<=0x11e)?code-0x101:30;
        if(next>start){
            ps_dec->u2_mb_y=start;ps_dec->u2_mb_x=0;
            fill_gap(ps_dec,next);
            ps_dec->u2_mb_y=next;
            ps_dec->u2_num_mbs_left=(30-next)*45;
            i4_cur_row=next;i4_continue_decode=next<30;
            continue;
        }
    }
}
