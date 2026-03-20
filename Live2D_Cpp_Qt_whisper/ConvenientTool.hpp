#pragma once

#include <QJsonObject>
#include <QJsonValue>
#include <QString>

namespace ConvenientTool_Impl {
    // 默认值 trait，可针对自定义类型扩展
    template <typename T>
    struct DefaultValue {
        static T value()
        {
            return T{};
        }
    };

    // 递归终止：只剩一个键，取值
    template <typename _T>
    _T _GetValue(const QJsonObject& obj, const QString& key)
    {
        if (!obj.contains(key))
        {
            return DefaultValue<_T>::value();
        }
        const QJsonValue jv = obj[key];
        // 支持直接返回 QJsonObject / QJsonArray
        if constexpr (std::is_same_v<_T, QJsonObject>)
        {
            return jv.toObject();
        }
        else if constexpr (std::is_same_v<_T, QJsonArray>)
        {
            return jv.toArray();
        }
        else
        {
            return jv.toVariant().value<_T>();  // int/double/bool/QString 等
        }
    }
    template <typename _T, typename... Args>
    _T _GetValue(const QJsonObject& obj, const QString& first, Args... rest)
    {
        if (!obj.contains(first))
        {
            return DefaultValue<_T>::value();
        }
        const QJsonValue jv = obj[first];
        if (!jv.isObject())                 // 中间层必须是 object
        {
            return DefaultValue<_T>::value();
        }
        return ConvenientTool_Impl::_GetValue<_T>(jv.toObject(), rest...);
    }

    template <typename T>
    bool _SetValue(QJsonObject& obj, const T& val, const QString& key)
    {
        if constexpr (std::is_same_v<T, QJsonObject>)
            obj[key] = val;
        else if constexpr (std::is_same_v<T, QJsonArray>)
            obj[key] = val;
        else
            obj[key] = QJsonValue::fromVariant(QVariant::fromValue(val));
        return true;
    }
    template <typename T, typename... Args>
    bool _SetValue(QJsonObject& obj, const T& val, const QString& first, Args... rest)
    {
        if (!obj.contains(first) || !obj[first].isObject())
            obj[first] = QJsonObject{};          // 自动建路
        return _SetValue(obj[first].toObject(), val, rest...);
    }
}

namespace ConvenientTool {
    // 对外接口
    template <typename _T, typename... Args>
    _T GetValueFromQJson(const QJsonObject& qJson, Args... _args)
    {
        static_assert((std::is_convertible_v<Args, QString> && ...),
            "All keys must be convertible to QString");
        return ConvenientTool_Impl::_GetValue<_T>(qJson, QString(_args)...);
    }

    template <typename _T, typename... Args>
    bool SetQJsonValue(QJsonObject& root, const _T& _value, Args... _keys)
    {
        static_assert((std::is_constructible_v<Args, QString> && ...),
            "All keys must be convertible to QString");
        return ConvenientTool_Impl::_SetValue(root, _value, QString(_keys)...);
    }
}