import Foundation

class XPCClient: ObservableObject {
    @Published var isConnected = false
    @Published var metrics: [Metric] = []
    
    func connect() {
        print("XPCClient: Connecting...")
        // Simulate connection for UI testing
        DispatchQueue.main.asyncAfter(deadline: .now() + 1.0) {
            self.isConnected = true
            self.fetchMetrics()
        }
    }
    
    func fetchMetrics() {
        // Simulate fetching data
        Timer.scheduledTimer(withTimeInterval: 1.0, repeats: true) { _ in
            self.metrics = [
                Metric(label: "CPU Die", value: Double.random(in: 40...80), unit: "C"),
                Metric(label: "Fan 1", value: Double.random(in: 1000...3000), unit: "RPM")
            ]
        }
    }
}
