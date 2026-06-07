for spec in "N:#cc3333" "S:#33cc33" "W:#3333cc" "E:#cccc33"; do
    L=${spec%%:*}
    C=${spec##*:}
    magick -size 64x64 "xc:$C" -font /System/Library/Fonts/Supplemental/Arial.ttf \
        -fill white -gravity center -pointsize 50 +antialias \
        -annotate 0 "$L" -colors 4 "$L.xpm"
done
