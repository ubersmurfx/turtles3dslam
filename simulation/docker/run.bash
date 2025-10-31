#!/bin/bash

SIM_ROOT="$( cd "$( dirname "${BASH_SOURCE[0]}" )/.." && pwd )"

xhost +local:docker > /dev/null || true

GPU_FLAG=""
if [ -n "$(which nvidia-smi)" ] && [ -n "$(nvidia-smi)" ]; then
    # configurate nvidia in host: nvidia-smi &&     sudo nvidia-ctk runtime configure --runtime=docker && sudo systemctl restart docker
    GPU_FLAG="--runtime=nvidia  --gpus all    -e NVIDIA_DRIVER_CAPABILITIES=all  "
fi

### DOCKER RUN ----------------------------------------------------------- #

docker run  -d -ti --rm \
            ${GPU_FLAG} \
            -e DISPLAY=${DISPLAY} \
            -e "QT_X11_NO_MITSHM=1" \
            -e "ROS_DOMAIN_ID=55" \
            -e XAUTHORITY \
            -v /tmp:/tmp:rw \
            -v /dev:/dev:rw \
            -v ~/.ssh:/home/ros/.ssh:ro \
            -v /tmp/.X11-unix:/tmp/.X11-unix:rw \
            -v /etc/localtime:/etc/localtime:ro \
            -v ${SIM_ROOT}/docker/user-bashrc:/home/ros/.bashrc \
            -v ${SIM_ROOT}/workspace:/home/ros/workspace \
            --net=host \
            --privileged \
            --name "hsl_kobuki_simulation" "hsl_kobuki_simulation"  \
            /usr/sbin/sshd -D -p 2025
