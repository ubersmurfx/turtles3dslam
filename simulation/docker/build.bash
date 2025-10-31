#!/bin/bash


ROOT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )/.." && pwd )"


#xhost +local:docker > /dev/null || true

IMG_NAME="hsl_kobuki_simulation"

### Docker build -------------------------------------------------------- #


docker build -t ${IMG_NAME} -f ${ROOT_DIR}/docker/dockerfile ${ROOT_DIR} \
                            --network=host  