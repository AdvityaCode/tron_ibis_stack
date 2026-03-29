#!/bin/bash

# Configuration
HOSTNAME="n100_ethernet"
IP="192.168.1.100"
USERNAME="crest"

# Add to /etc/hosts if not already present
if ! grep -q "$HOSTNAME" /etc/hosts; then
    echo "Adding $HOSTNAME to /etc/hosts..."
    echo "$IP $HOSTNAME" | sudo tee -a /etc/hosts > /dev/null
else
    echo "$HOSTNAME already in /etc/hosts, skipping..."
fi

# Add SSH alias to .bashrc if not already present
if ! grep -q "alias ssh_n100" ~/.bashrc; then
    echo "Adding SSH alias to .bashrc..."
    echo "alias ssh_n100='ssh -X $USERNAME@$HOSTNAME'" >> ~/.bashrc
    echo "SSH alias added. Run 'source ~/.bashrc' to activate it immediately."
else
    echo "SSH alias already in .bashrc, skipping..."
fi

echo "Done!"
