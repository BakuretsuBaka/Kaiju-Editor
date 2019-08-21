#!/bin/sh

version="$(git describe --abbrev=0)";

sed -e "s/\${VERSION}/$version/g" public/index.template.html > public/index.html
