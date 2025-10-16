import subprocess
import socket

# Website to block
BLOCK_DOMAIN = "msrit.edu"

def get_ip(domain):
    """Resolve domain to IP address."""
    try:
        return socket.gethostbyname(domain)
    except socket.gaierror:
        print(f"[!] Could not resolve {domain}")
        return None

def block_website(domain):
    ip = get_ip(domain)
    if not ip:
        return
    try:
        # Add iptables rule to block outgoing traffic to the IP
        subprocess.run(
            ["sudo", "iptables", "-A", "OUTPUT", "-d", ip, "-j", "DROP"],
            check=True
        )
        print(f"[+] Blocked {domain} ({ip}) successfully!")
    except subprocess.CalledProcessError:
        print("[!] Failed to block the website. Are you running as root?")

def unblock_website(domain):
    ip = get_ip(domain)
    if not ip:
        return
    try:
        # Remove iptables rule
        subprocess.run(
            ["sudo", "iptables", "-D", "OUTPUT", "-d", ip, "-j", "DROP"],
            check=True
        )
        print(f"[+] Unblocked {domain} ({ip}) successfully!")
    except subprocess.CalledProcessError:
        print("[!] Failed to unblock the website.")

if __name__ == "__main__":
    print("1. Block website")
    print("2. Unblock website")
    choice = input("Select option: ").strip()

    if choice == "1":
        block_website(BLOCK_DOMAIN)
    elif choice == "2":
        unblock_website(BLOCK_DOMAIN)
    else:
        print("Invalid option.")
