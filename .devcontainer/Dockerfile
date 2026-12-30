FROM mcr.microsoft.com/devcontainers/python:3.12-bookworm

ARG USERNAME=vscode

# Command-line tools
RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        curl \
        jq \
        netcat-openbsd \
        unzip \
        usbutils \
        zip \
    && rm -rf /var/lib/apt/lists/*

# PlatformIO Core (pio CLI). Toolchains/frameworks are downloaded on first build
# into ~/.platformio, which is kept in a named volume (see devcontainer.json).
RUN pip install --no-cache-dir -U platformio

# Serial access to the ESP32 (/dev/ttyUSB*, /dev/ttyACM*) is owned by group dialout.
# Prepare ~/.platformio so the named volume gets the right owner.
RUN usermod -aG dialout vscode \
    && mkdir -p /home/vscode/.platformio \
    && chown -R vscode:vscode /home/vscode/.platformio

RUN echo "alias ls='ls --color=auto'" >> /home/${USERNAME}/.bashrc \
    && echo "alias ll='ls -alF'" >> /home/${USERNAME}/.bashrc \
    && echo "alias la='ls -A'" >> /home/${USERNAME}/.bashrc \
    && echo "alias l='ls -CF'" >> /home/${USERNAME}/.bashrc \
    && echo "alias ..='cd ..'" >> /home/${USERNAME}/.bashrc

USER ${USERNAME}