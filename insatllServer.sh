#!/bin/bash

set -e
rm -rf build
mkdir build
cd build

cmake ..
make -j$(nproc)
sudo make install

sudo chmod +x /usr/local/bin/EpollServer

sudo systemctl daemon-reload

echo "Включение сервиса"
sudo systemctl enable EpollServer.service

echo "Теперь можно выполнять данные команды:"
echo "1. sudo systemctl restart EpollServer.service"
echo "2. sudo systemctl start EpollServer.service"
echo "3. sudo systemctl stop EpollServer.service"
echo "4. sudo systemctl status EpollServer.service"

