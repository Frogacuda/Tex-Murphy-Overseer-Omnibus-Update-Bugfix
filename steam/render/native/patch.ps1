$p=Get-Content ittiam/decoder/impeg2d_dec_hdr.c -Raw
$p=$p.Replace("IMPEG2D_ERROR_CODES_T impeg2d_dec_slice(dec_state_t *ps_dec)",(Get-Content conceal.inc -Raw)+"`nIMPEG2D_ERROR_CODES_T impeg2d_dec_slice(dec_state_t *ps_dec)").Replace("ps_dec->u2_mb_y    = u4_slice_vertical_position;", "fill_gap(ps_dec,u4_slice_vertical_position); ps_dec->u2_mb_y    = u4_slice_vertical_position;")
$p.Replace('e_error = impeg2d_dec_slice(ps_dec);',(Get-Content row.inc -Raw))|Set-Content recovered.c
