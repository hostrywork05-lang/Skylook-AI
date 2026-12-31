# Skylook Microsoft Store build

The MSIX uses the Windows package manager to install and launch Skylook directly. The native self-copy installer is excluded. This is an x64 .NET Framework desktop package. The hosted test exercises the unpackaged program with offline fixtures and checks package creation and extraction. It does not certify Store installation or live AI functionality.

Without publisher details the workflow produces an unsigned TEST-ONLY archive. Never upload that archive to the Store or ask customers to trust a test certificate.

After reserving the product name, map Partner Center Product identity to GitHub Actions repository variables. Values are visible in the resulting manifest. Do not enter keys or tokens.

| Variable | Value |
| --- | --- |
| STORE_NAME | Package/Identity/Name |
| STORE_PUBLISHER | Package/Identity/Publisher including CN= |
| STORE_DISPLAY | Package/Properties/PublisherDisplayName |
| STORE_TITLE | Exact reserved app name |

Run Microsoft Store MSIX manually. Submit the resulting Submission file through Partner Center after reviewing the listing, screenshots, privacy policy, age rating and test instructions. No account access or submission is automated.

Restricted capability rationale for review — Skylook is a full-trust Win32 tray program using a global shortcut, Windows speech, per-user protected storage and user-approved screen capture. Review optional desktop automation and model access with the certification team. The app does not require startup at login.
