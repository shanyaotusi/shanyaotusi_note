
## Yazi

```sh
dnf copr enable lihaohong/yazi
```

报错如下：
```sh
The Fedora Project does not exercise any power over the contents of
this repository beyond the rules outlined in the Copr FAQ at
<https://docs.copr.fedorainfracloud.org/user_documentation.html#what-i-can-build-in-copr>,
and packages are not held to any quality or security level.

Please do not file bug reports about these packages in Fedora
Bugzilla. In case of problems, contact the owner of this repository.
Is this ok [y/N]: y
filesystem error: cannot set permissions: No such file or directory [/etc/yum.repos.d/_copr:copr.fedorainfracloud.org:lihaohong:yazi.repo]
```

重新执行如下：

```sh
sudo mkdir -p /etc/yum.repos.d
sudo curl -o /etc/yum.repos.d/_copr:copr.fedorainfracloud.org:lihaohong:yazi.repo \
  https://copr.fedorainfracloud.org/coprs/lihaohong/yazi/repo/fedora-45/lihaohong-yazi-fedora-45.repo
```


```sh
dnf install yazi
```
dnf will install recommended dependencies automatically.


copy to .bashrc/.zshrc

```sh
function y() {
	local tmp cwd; tmp="$(mktemp -t "yazi-cwd.XXXXXX")"
	command yazi "$@" --cwd-file="$tmp"
	IFS= read -r -d '' cwd < "$tmp"
	[ "$cwd" != "$PWD" ] && [ -d "$cwd" ] && builtin cd -- "$cwd" || builtin true
	command rm -f -- "$tmp"
}
```


