#!/bin/sh

cd "${0%/*}"

rm -rf icons;
mkdir icons;

shopt -s nullglob
list=(resources/icons/icon-*.png);

for i in "${list[@]}";
do
   size=$(echo "$i" | grep -o -E "[0-9]+x[0-9]+");
   mkdir icons/"$size";
   cp "$i" icons/"$size"/kame-editor.png;
done

mkdir icons/scalable;
cp resources/icons/icon.svg icons/scalable/kame-editor.svg;
