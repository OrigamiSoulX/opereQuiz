# bash monta.sh <video finale.mp4>. Il suono comincia 4,243 s dopo l'inizio della ripresa ("inizio" scritto da film.js audio): se cambia, cambia adelay.
# apertura 5 s, opera 103.5 s, chiusura 6 s
cd "${SOS_OUT:-/tmp/sos-video}" || exit 1
ffmpeg -v error -y -i suono.webm -ac 2 -ar 48000 suono.wav
c(){ echo "["$1":v]format=rgba,fade=in:st=$2:d=0.7:alpha=1,fade=out:st=$3:d=0.7:alpha=1[k"$1"]"; }
ffmpeg -v error -y -f lavfi -i color=black:s=1920x1080:r=30:d=114.5 -framerate 30 -i finale/%05d.jpg -i suono.wav \
 $(for k in apre chiude nota c1 c2 c3 c4 c5 c6; do echo -loop 1 -framerate 30 -t 114.5 -i t_$k.png; done) -filter_complex "
[1:v]fade=in:st=0:d=0.6,fade=out:st=102.6:d=0.9,setpts=PTS+5/TB[op];[0:v][op]overlay=(W-w)/2:0:eof_action=pass[b0];
$(c 3 0.1 4.3);$(c 4 108.6 113.7);$(c 5 5.6 107.4);$(c 6 5.4 9.7);$(c 7 11 20);$(c 8 21.4 44.8);$(c 9 46.5 57);$(c 10 67.5 75.2);$(c 11 76.4 84.6);
[b0][k3]overlay=enable='lt(t,5)'[b1];[b1][k4]overlay=enable='gt(t,108.5)'[b2];[b2][k5]overlay[b3];[b3][k6]overlay[b4];[b4][k7]overlay[b5];[b5][k8]overlay[b6];[b6][k9]overlay[b7];[b7][k10]overlay[b8];[b8][k11]overlay,format=yuv420p[v];
[2:a]adelay=9243|9243,apad,atrim=0:114.5,afade=out:st=109.5:d=4.8,loudnorm=I=-16:TP=-1.5:LRA=11,aresample=48000[a]" -map "[v]" -map "[a]" -t 114.5 -c:v libx264 -preset medium -crf 19 -c:a aac -b:a 192k -movflags +faststart "$1"
