# OpenConnect with GlobalProtect browser login

This is a fork of [OpenConnect](https://www.infradead.org/openconnect/), built on
[lukealonso/openconnectgp](https://github.com/lukealonso/openconnectgp/tree/gp), for
GlobalProtect VPNs that sign you in through your default web browser (SAML / CAS single sign-on).

What this fork fixes on top of that branch:

* **Retry after a failed login.** The wait for the browser no longer spins forever. It times out
  after 5 minutes and stops on cancel or Ctrl-C, so a failed or abandoned login can simply be tried again.
* **`sudo openconnect` on Wayland.** The browser is opened as you, in your desktop session, instead of as root.
* **Gateways that ask for their own login.** When a gateway rejects the portal's cookie and runs a
  second browser login, the token from that login is now sent to it. Previously this looped forever.
* **No endless browser windows.** If the server rejects the browser login twice, it stops with an error.

Tested on Ubuntu 26.04 with KDE Plasma on Wayland and Google Chrome, both from the command line
and from the KDE network applet. Other desktops and distributions are untested.

## Install (Ubuntu / Debian)

Install the build tools and libraries:

```bash
sudo apt install build-essential autoconf automake libtool pkg-config gettext libxml2-dev libssl-dev zlib1g-dev liblz4-dev vpnc-scripts
```

Get the source:

```bash
git clone https://github.com/joshabb/openconnectgp.git
```

```bash
cd openconnectgp
```

Build it. The `--libdir=/usr/lib` setting matters: it puts this library ahead of the distribution's
own `libopenconnect`, so the NetworkManager and KDE VPN plugins use it too.

```bash
./autogen.sh
```

```bash
./configure --prefix=/usr --libdir=/usr/lib --sysconfdir=/etc --localstatedir=/var
```

```bash
make -j"$(nproc)"
```

Install it:

```bash
sudo make install
```

```bash
sudo ldconfig
```

Optionally, stop apt from replacing the patched build on a later upgrade:

```bash
sudo apt-mark hold openconnect
```

Check that it runs:

```bash
openconnect --version
```

If that fails with a missing shared library after a distribution upgrade, rebuild and reinstall
with the steps above.

## Connect from the command line

Replace `vpn.example.com` with your GlobalProtect portal:

```bash
sudo openconnect --protocol=gp --useragent="PAN GlobalProtect" vpn.example.com
```

1. Your browser opens the sign-in page. Log in.
2. When the browser asks whether to open `xdg-open` (the `globalprotectcallback` link), allow it.
   That hands the login back to OpenConnect.
3. Pick a gateway when prompted. Some gateways open a second sign-in; complete that one too.

The VPN stays up while the command runs. Press Ctrl-C to disconnect.

If no browser window appears, the terminal prints an address to open yourself.

If the gateway warns about a missing HIP report and internal sites are blocked, add
`--csd-wrapper=/usr/libexec/openconnect/hipreport.sh` to the command.

## Connect from the KDE network applet

Install the NetworkManager plugin if you don't have it:

```bash
sudo apt install network-manager-openconnect plasma-nm
```

Create the connection, again replacing `vpn.example.com`:

```bash
nmcli connection add type vpn vpn-type openconnect con-name "GlobalProtect" connection.autoconnect no connection.permissions "user:$USER" vpn.data "gateway=vpn.example.com,protocol=gp,useragent=PAN GlobalProtect,authtype=password,cookie-flags=2,gateway-flags=2,gwcert-flags=2,resolve-flags=2,certsigs-flags=0,enable_csd_trojan=no,pem_passphrase_fsid=no,prevent_invalid_cert=no,stoken_source=disabled"
```

Then click the network icon in the system tray and connect to "GlobalProtect". If the applet does
not react, log out and back in once so Plasma loads the new library.

## Troubleshooting

* **The browser cannot open the sign-in page.** The page is a file under `~/.cache/openconnect`.
  Browsers installed as snaps cannot read hidden folders in your home directory; use a browser
  installed as a regular package.
* **"Timed out waiting for browser login".** The login was not finished within 5 minutes, or the
  `xdg-open` prompt was dismissed. Run the command again.
* **"Server rejected the browser login".** The gateway refused the sign-in twice. Try another gateway.

---

# OpenConnect

OpenConnect is an SSL VPN client initially created to support [Cisco's AnyConnect SSL VPN](https://www.cisco.com/site/us/en/products/security/secure-client/index.html).

It has since been ported to support the Juniper SSL VPN (which is now known as [Pulse Connect Secure](https://www.ivanti.com/products/connect-secure-vpn)),
the [Palo Alto Networks GlobalProtect SSL VPN](https://www.paloaltonetworks.com/features/vpn)
the [F5 Big-IP SSL VPN](https://www.f5.com/products/big-ip-services),
and the [Fortinet FortiGate SSL VPN](https://www.fortinet.com/products/vpn).</p>

An openconnect VPN server (ocserv), which implements an improved version of the Cisco AnyConnect protocol, has also been written.
You can find it on Gitlab at [https://gitlab.com/openconnect/ocserv](https://gitlab.com/openconnect/ocserv).

If you're looking for the standard `vpnc-script`, which is invoked by OpenConnect for routing and DNS setup,
you can find it on Gitlab at [https://gitlab.com/openconnect/vpnc-scripts](https://gitlab.com/openconnect/vpnc-scripts).

## Licence

OpenConnect is released under the [GNU Lesser Public License, version 2.1](https://www.infradead.org/openconnect/licence.html).

## Documentation

Documentation for OpenConnect is built from the `www/` directory in this repository, and lives in rendered form at [https://www.infradead.org/openconnect](https://www.infradead.org/openconnect).

Commonly-sought documentation:

* [Manual](https://www.infradead.org/openconnect/manual.html)
* [Getting Started / Building](https://www.infradead.org/openconnect/building.html) (includes build instructions)
* [Packages](https://www.infradead.org/openconnect/packages.html)
   (including latest development build of the CLI [for 64-bit Windows](https://gitlab.com/openconnect/openconnect/-/jobs/artifacts/master/raw/openconnect-installer-MinGW64-GnuTLS.exe?job=MinGW64/GnuTLS),
   and [for 32-bit Windows](https://gitlab.com/openconnect/openconnect/-/jobs/artifacts/master/raw/openconnect-installer-MinGW32-GnuTLS.exe?job=MinGW32/GnuTLS))
* [Contribute](https://www.infradead.org/openconnect/contribute.html)
* [Mailing list / Help](https://www.infradead.org/openconnect/mail.html)
* [GUIs / Front Ends](https://www.infradead.org/openconnect/gui.html)
* [VPN Server / ocserv](https://www.infradead.org/ocserv/)
* [Protocol-specific details](https://www.infradead.org/openconnect/protocols.html)
