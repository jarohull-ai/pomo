#include "theme.h"
#include <QMap>

QString Theme::palette(const QString &scheme, const QString &name)
{
    // Simple color palette
    static const QMap<QString, QMap<QString, QString>> schemes = {
        {"omarchy", {
            {"accent", "#31f7a5"},
            {"bg", "#101c24"},
            {"text", "#effaff"},
            {"border", "#143641"}
        }},
        {"ice", {
            {"accent", "#70ddff"},
            {"bg", "#0a1419"},
            {"text", "#c0e9f3"},
            {"border", "#1a3344"}
        }},
        {"amber", {
            {"accent", "#ffbb66"},
            {"bg", "#1a1410"},
            {"text", "#f5e6d3"},
            {"border", "#3d2f1f"}
        }}
    };

    if (schemes.contains(scheme)) {
        auto scheme_colors = schemes[scheme];
        if (scheme_colors.contains(name))
            return scheme_colors[name];
    }

    // Fallback
    return name == "accent" ? "#31f7a5" : "#ffffff";
}
