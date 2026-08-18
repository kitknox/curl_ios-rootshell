// swift-tools-version: 5.9
import PackageDescription

let package = Package(
    name: "curl_ios-rootshell",
    platforms: [
        .iOS(.v14),
        .macCatalyst(.v14),
        .visionOS(.v1),
    ],
    products: [
        .library(name: "curl_ios", targets: ["curl_ios"]),
    ],
    targets: [
        .binaryTarget(
            name: "curl_ios",
            url: "https://github.com/kitknox/curl_ios-rootshell/releases/download/v0.1.0/curl_ios.xcframework.zip",
            checksum: "e23ee4b738fb26404ffdbbbde5abd3fdd95c55fcc88c915ffa3114b42cb4b7b5"
        ),
    ]
)
