
## Base 

```sh
sudo dnf install gcc g++ make cmake gdb clang

# some other toolsets
# ...

```

## zsh

```sh
sudo dnf install zsh

# 更改默认shell
chsh -s $(which zsh)

# starship
# fedora-45 
sudo mkdir -p /etc/yum.repos.d
sudo curl -L -o /etc/yum.repos.d/_copr:copr.fedorainfracloud.org:atim:starship.repo \
  https://copr.fedorainfracloud.org/coprs/atim/starship/repo/fedora-45/atim-starship-fedora-45.repo
sudo dnf makecache
sudo dnf install starship

```
从~/.bashrc迁移环境变量...

# nerd font icons

╭─[username@host][~/directory][ main]
╰─
       ⏽ 󰖭     
   󱑍

╰─

╰─

  branch
  conflict
  changed
  staged changes

## use starship and set transient bash

```sh
git clone --recursive --depth 1 --shallow-submodules https://github.com/akinomyoga/ble.sh.git
make -C ble.sh install PREFIX=~/.local
```

```bash
# in ~/.bashrc
# ble.sh
[[ $- == *i* ]] && source ~/.local/share/blesh/ble.sh --noattach

# starship
eval "$(starship init bash)"

# ble.sh
[[ ! ${BLE_VERSION-} ]] || ble-attach
# 开启瞬态提示符
bleopt prompt_ps1_transient=trim
bleopt prompt_ps1_final='$(starship module character)'
```

## Nvm

```sh
curl -o- https://raw.githubusercontent.com/nvm-sh/nvm/v0.39.7/install.sh | bash

source ~/.bashrc

```

## Git and ssh-key

```sh

sodu dnf install git

# global settings
git config --global user.name "Your Name"
git config --global user.email "your_email@example.com"


ssh-keygen -t ed25519 -C "your_email@example.com"

cat ~/.ssh/id_ed25519.pub
# 复制输出的内容，然后去 GitHub → Settings → SSH and GPG keys → New SSH Key，粘贴并保存。

```


