// Tailscale sur cet ordinateur.
#pragma once

#include <QJsonObject>
#include <QString>
#include <optional>

namespace tailscale {

/// Tag Tailscale des machines dépannées (règles d'accès du réseau Tailscale)
inline constexpr char TAG[] = "tag:depannage";

/// Sortie JSON de « tailscale status » ; rien si tailscaled ne répond pas.
/// SOCKET : celui d'une autre instance de tailscaled que celle du système.
/// Attend la réponse : pas dans le fil d'une fenêtre.
std::optional<QJsonObject> status(const QString& socket = {});

}  // namespace tailscale
