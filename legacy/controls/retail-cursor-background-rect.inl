{
    if (normalize) {
        if (x1 < x2 + 0) {
            left = x1;
            right = x2;
        } else {
            left = x2;
            right = x1;
        }
        if (y1 < y2 + 0) {
            top = y1;
            bottom = y2;
        } else {
            top = y2;
            bottom = y1;
        }
    } else {
        left = x1;
        right = x2;
        top = y1;
        bottom = y2;
    }
}
